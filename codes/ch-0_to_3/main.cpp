#include "unit_converter.h"
#include <iostream>

int main()
{
    std::cout << "Enter temperature in Celsius: ";
    double celsius{getUserInput()};
    std::cout << "Fahrenheit: " << celsiusToFahrenheit(celsius) << std::endl;
    std::cout << "Kelvin: " << celsiusToKelvin(celsius) << std::endl;
    std::cout << "Enter distance in Kilometers: ";
    double kilometers{getUserInput()};
    std::cout << "Miles: " << kilometerToMiles(kilometers) << std::endl;
    std::cout << "Enter weight in kilograms: ";
    double kilograms{getUserInput()};
    std::cout << "Pounds: " << kilogramsToPounds(kilograms) << std::endl;
    return 0;
}