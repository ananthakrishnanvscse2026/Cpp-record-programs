#include <iostream>
using namespace std;

// Unit definitions
struct Meter
{
    static constexpr double factor = 1.0;
};

struct Kilometer
{
    static constexpr double factor = 1000.0;
};

struct Centimeter
{
    static constexpr double factor = 0.01;
};

// Template class for type-safe quantity
template <typename Unit>
class Quantity
{
private:
    double value;

public:
    constexpr Quantity(double v) : value(v) {}

    constexpr double getValue() const
    {
        return value;
    }

    // Operator overloading for addition
    constexpr Quantity operator+(const Quantity& other) const
    {
        return Quantity(value + other.value);
    }

    // Operator overloading for comparison
    constexpr bool operator==(const Quantity& other) const
    {
        return value == other.value;
    }
};

// Template conversion function
template <typename ToUnit, typename FromUnit>
constexpr Quantity<ToUnit> convert(
    const Quantity<FromUnit>& quantity)
{
    double baseValue =
        quantity.getValue() * FromUnit::factor;

    double convertedValue =
        baseValue / ToUnit::factor;

    return Quantity<ToUnit>(convertedValue);
}

int main()
{
    // Existing functionality
    constexpr Quantity<Meter> distance(5000);

    constexpr auto km =
        convert<Kilometer>(distance);

    constexpr auto cm =
        convert<Centimeter>(distance);

    cout << "Distance in Meters: "
         << distance.getValue() << " m" << endl;

    cout << "Distance in Kilometers: "
         << km.getValue() << " km" << endl;

    cout << "Distance in Centimeters: "
         << cm.getValue() << " cm" << endl;

    // NEW: Operator overloading - Addition
    Quantity<Meter> d1(2000);
    Quantity<Meter> d2(3000);

    auto total = d1 + d2;

    cout << "\n--- New Features ---" << endl;

    cout << "First Distance: "
         << d1.getValue() << " m" << endl;

    cout << "Second Distance: "
         << d2.getValue() << " m" << endl;

    cout << "Total Distance: "
         << total.getValue() << " m" << endl;

    // NEW: Operator overloading - Comparison
    if (d1 == d2)
        cout << "Both distances are equal" << endl;
    else
        cout << "Both distances are not equal" << endl;

    return 0;
}
