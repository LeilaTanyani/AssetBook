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
    std::cout << "Deleting Car with market value: "
              << car << '\n';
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

private:
    int model;
    std::string color;
};

template <typename Derived, typename... Ts>
auto generateCar(Ts &&...params)
{
    std::unique_ptr<Car, decltype(loggingDel)> pCar(nullptr, loggingDel);
    pCar.reset(new Derived(std::forward<Ts>(params)...));
    return pCar;
}

int main()
{
#ifdef ENABLE_ROUND1_BUG
   {
        auto c = new Nissan(2014, "white");

        // bad code
        std::shared_ptr<Nissan> cp1(c);
        std::shared_ptr<Nissan> cp2(c);

        std::cout << "Round1. cp1 use_count: " << cp1.use_count() << ", cp2 use_count: " << cp2.use_count() << '\n';
    }
#endif

    { // the fix
        std::shared_ptr<Nissan> cp1(new Nissan(2014, "white"), loggingDel);
        std::shared_ptr<Nissan> cp2(cp1);

        std::cout << "Round2. cp1 use_count: " << cp1.use_count() << ", cp2 use_count: " << cp2.use_count() << '\n';
    }

    return 0;
}
