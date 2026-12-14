#include "print.h"

#include <iostream>
#include <iomanip>

void printStat(std::string_view label, int value)
{
    std::cout << label << value << '\n';
}

void printStat(std::string_view label, long long value)
{
    std::cout << label << value << '\n';
}

void printStat(std::string_view label, double value, int decimals)
{
    std::cout << label
              << std::fixed
              << std::setprecision(decimals)
              << value << '\n';
}