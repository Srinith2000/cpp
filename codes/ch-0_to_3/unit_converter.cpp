#include <iostream>
#include "unit_converter.h"
double getUserInput()
{
    double c{};
    std::cin >> c;
    return c;
}

double celsiusToFahrenheit(double c)
{
    return c * 9.0 / 5.0 + 32.0;
}

double celsiusToKelvin(double c)
{
    return c + 273.15;
}

double kilometerToMiles(double km)
{
    return km * 0.621371;
}

double kilogramsToPounds(double kg)
{
    return kg * 2.20462;
}