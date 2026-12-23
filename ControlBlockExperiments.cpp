
/* The design with all the bugs on the earth */

#include <memory>
#include <utility>
#include <iostream>
#include <vector>
#include <string>

class Car
{
public:
    virtual ~Car() = default;
    virtual std::string getInfo() const = 0;

private:
};

void makeLogEntry(Car *car)
{
    std::cout << "Deleting Car "
              << car->getInfo() << '\n';
};

auto loggingDel = [](Car *c)
{
    makeLogEntry(c);
    delete c;
};

class Nissan : public Car
{
public:
    Nissan(int model, std::string color) : model(model), color(color)
    {
    }

    std::string getInfo() const override
    {
        return std::to_string(model) + " : " + color;
    }

    void increment();

private:
    int model;
    std::string color;
    std::vector<std::shared_ptr<Nissan>> incrementedNissans;
};

void Nissan::increment()
{
    model = model + 1;
    incrementedNissans.emplace_back(this);// we are passing a raw pointer (*this) to a container of shared pointers 
}

template <typename Derived, typename... Ts>
auto generateCar(Ts &&...params)
{
    std::shared_ptr<Car> pCar(new Derived(std::forward<Ts>(params)...), loggingDel);
    return pCar;
}

int main()
{
#ifdef ENABLE_ROUND1_BUG
    {
        auto c = new Nissan(2014, "white");

        // bad design
        std::shared_ptr<Nissan> cp1(c);
        std::shared_ptr<Nissan> cp2(c);

        std::cout << "Round1. cp1 use_count: " << cp1.use_count() << ", cp2 use_count: " << cp2.use_count() << '\n';
    }
#endif

    { // the fix
        std::shared_ptr<Nissan> cp1(new Nissan(2014, "white"), loggingDel);
        std::shared_ptr<Nissan> cp2(cp1);

        std::cout << "Round2. cp1 use_count: " << cp1.use_count() << ", cp2 use_count: " << cp2.use_count() << '\n';
    }// cp2 and cp1 are destroyed, use_count goes 2 → 1 → 0, loggingDel runs, and the control block is freed

#ifdef ENABLE_ROUND3_BUG
    {
        std::shared_ptr<Nissan> cp3(new Nissan(2014, "white"), loggingDel);
        cp3->increment();

        std::cout << "Round3. cp3 use_count: " << cp3.use_count() << '\n';
    }
#endif

    return 0;
}
