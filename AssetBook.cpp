#include <memory>
#include <utility>
#include <iostream>
#include <vector>

// our base class
class Investment
{

public:
    virtual ~Investment() = default;
    virtual double marketValue() const = 0;

private:
};

void makeLogEntry(Investment *investmentPtr)
{
    std::cout << "Deleting Investment with market value: "
              << investmentPtr->marketValue() << '\n';
}

// custom deleter defined at scope so both makeInvestment and main share its exact type
auto deleteInvestment = [](Investment *investmentPtr)
{
    makeLogEntry(investmentPtr);
    delete investmentPtr;
};

// factory function
template <typename Derived, typename... Ts>
auto makeInvestment(Ts &&...params)
{
    std::unique_ptr<Investment, decltype(deleteInvestment)> pInv(nullptr, deleteInvestment);
    pInv.reset(new Derived(std::forward<Ts>(params)...));
    return pInv;
}

// A derived class
class Stock : public Investment
{
public:
    Stock(double shares, double pricePerShare) : shares(shares), pricePerShare(pricePerShare)
    {
    }

    double marketValue() const override
    {
        return shares * pricePerShare;
    }

private:
    double shares;
    double pricePerShare;
};

// A derived class
class Option : public Investment
{
public:
    Option(int contracts, double premium) : contracts(contracts), premium(premium) // Ts... Handles Mixed Types Effortlessly
    {
    }

    double marketValue() const override
    {
        return contracts * premium * 100;
    }

private:
    double contracts;
    double premium;
};

int main()
{

    std::vector<std::unique_ptr<Investment, decltype(deleteInvestment)>> portfolio;

    auto ptr1 = makeInvestment<Stock>(25.0, 120.0); // we match wiith make_unique<>(), reset()
    auto ptr2 = makeInvestment<Option>(2, 10.1);

    portfolio.push_back(std::move(ptr1));
    portfolio.push_back(std::move(ptr2));

    double total = 0.0;

    for (const auto &item : portfolio)
    {
        std::cout << item->marketValue() << std::endl;
        total += item->marketValue();
    }

    std::cout << "Total portfolio value: " << total << '\n';

    /*** The pointers' lifetime study ***/

    std::shared_ptr<Investment> sharedPtr1 = makeInvestment<Option>(4, 12.3);
    std::shared_ptr<Investment> sharedPtr2 = makeInvestment<Option>(4, 12.8); // adding size :-)

    std::cout << "sharedPtr1 use_count after creation: " << sharedPtr1.use_count() << '\n';

    std::vector<std::shared_ptr<Investment>> sharedPortfolio;
    sharedPortfolio.push_back(sharedPtr1); // copied, not moved!
    sharedPortfolio.push_back(sharedPtr2);

    std::cout << "sharedPtr1 use_count after push_back: " << sharedPtr1.use_count() << '\n';
    std::cout << "sharedPtr2 use_count after push_back: " << sharedPtr2.use_count() << '\n';

    sharedPtr1.reset();
    sharedPtr2.reset();

    std::cout << "After resetting local sharedPtr1 & sharedPtr2:\n";
    std::cout << "sharedPortfolio[0] use_count: " << sharedPortfolio[0].use_count() << '\n';
    std::cout << "sharedPortfolio[1] use_count: " << sharedPortfolio[1].use_count() << '\n';
    std::cout << "--- Leaving main() ---\n";

    return 0;
}