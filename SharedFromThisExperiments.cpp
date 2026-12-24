
/* using std::enable_shared_from_this to prevent a redundant control block. The design inherently introduces memory leak (the bug in Round 3)*/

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
};

void makeLogEntry(Car *car)
{
    std::cout << "Deleting Car "
              << car->getInfo() << '\n';
}

auto loggingDel = [](Car *c)
{
    makeLogEntry(c);
    delete c;
};

class Nissan : public Car, public std::enable_shared_from_this<Nissan>
{
public:
    std::string getInfo() const override
    {
        return std::to_string(model) + " : " + color;
    }

    void increment();

    template <typename... Ts>
    static std::shared_ptr<Nissan> create(Ts &&...params)
    {
        return std::shared_ptr<Nissan>(new Nissan(std::forward<Ts>(params)...), loggingDel);
    }

private:
    Nissan(int model, std::string color) : model(model), color(color) {}
    int model;
    std::string color;
    std::vector<std::shared_ptr<Nissan>> incrementedNissans;
};

void Nissan::increment()
{
    model = model + 1;
    incrementedNissans.emplace_back(shared_from_this());
}

int main()
{

#ifdef ENABLE_ROUND3_BUG
    std::weak_ptr<Nissan> observer;
    {
        auto cp3 = Nissan::create(2014, "white");
        observer = cp3;
        cp3->increment();

        std::cout << "Round3. cp3 use_count: " << cp3.use_count() << '\n';
    }

    std::cout << "Round3. after scope } use_count: " << observer.use_count()
              << ", expired: " << std::boolalpha << observer.expired() << '\n';
#endif

    return 0;
}

/* compile and run : g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -DENABLE_ROUND3_BUG SharedFromThisExperiments.cpp -o round3_test && ./round3_test*/

/*Expected output: Round3. cp3 use_count: 2
Round3. after scope } use_count: 1, expired: false */
