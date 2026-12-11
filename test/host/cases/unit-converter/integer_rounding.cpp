// Host checks for integer unit conversion rounding.
// Expectations are the confirmed display results, not the production bodies.
#include "utilities/unit_converter.h"

#include <cstdint>
#include <iostream>

namespace
{
int g_failures = 0;

void ExpectEq(const char *name, int32_t actual, int32_t expected)
{
    if (actual != expected)
    {
        std::cout << "FAIL " << name << " actual=" << actual << " expected=" << expected << "\n";
        ++g_failures;
        return;
    }
    std::cout << "ok " << name << "\n";
}

void ExpectFloat(const char *name, float actual, float expected)
{
    if (actual != expected)
    {
        std::cout << "FAIL " << name << " actual=" << actual << " expected=" << expected << "\n";
        ++g_failures;
        return;
    }
    std::cout << "ok " << name << "\n";
}

void CheckIntegerRounding()
{
    ExpectEq("1 bar to psi", UnitConverter::BarToPsiInt(1), 15);
    ExpectEq("1 celsius to fahrenheit", UnitConverter::CelsiusToFahrenheitInt(1), 34);
    ExpectEq("half psi positive", UnitConverter::BarToPsiInt(1184), 17173);
    ExpectEq("half psi negative", UnitConverter::BarToPsiInt(-1184), -17173);
    ExpectEq("fraction below half psi", UnitConverter::BarToPsiInt(2), 29);
    ExpectEq("negative fraction at least half fahrenheit", UnitConverter::CelsiusToFahrenheitInt(-21), -6);
    ExpectEq("1 bar to kpa", UnitConverter::BarToKpaInt(1), 100);
    ExpectEq("-1 bar to kpa", UnitConverter::BarToKpaInt(-1), -100);
    ExpectEq("0 bar to psi", UnitConverter::BarToPsiInt(0), 0);
    ExpectEq("0 celsius", UnitConverter::CelsiusToFahrenheitInt(0), 32);
    ExpectEq("-40 celsius", UnitConverter::CelsiusToFahrenheitInt(-40), -40);
    ExpectEq("100 celsius", UnitConverter::CelsiusToFahrenheitInt(100), 212);
    ExpectEq("negative 1 bar mirrors positive psi", UnitConverter::BarToPsiInt(-1), -15);
}

void CheckFloatInterfacesStayUnrounded()
{
    ExpectFloat("float 1 bar psi", UnitConverter::BarToPsi(1.0f), 1.0f * 14.5038f);
    ExpectFloat("float 1 celsius fahrenheit", UnitConverter::CelsiusToFahrenheit(1.0f),
                (1.0f * 9.0f / 5.0f) + 32.0f);
    ExpectFloat("float 1 bar kpa", UnitConverter::BarToKpa(1.0f), 100.0f);
}
} // namespace

int main()
{
    CheckIntegerRounding();
    CheckFloatInterfacesStayUnrounded();
    if (g_failures != 0)
    {
        std::cout << g_failures << " failure(s)\n";
        return 1;
    }
    std::cout << "unit-converter integer rounding: PASS\n";
    return 0;
}
