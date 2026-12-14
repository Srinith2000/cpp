#include <iostream>

#include "stats.h"



int main()
{
    char mode{};

    std::cout << "\nMode? (i = integers, d = decimals): ";
    std::cin >> mode;

    if (!std::cin)
    {
        std::cerr << "Invalid input.\n";
        return 1;
    }

    if (mode == 'i')
    {
        runStats<int, long long>();
    }
    else if (mode == 'd')
    {
        runStats<double, double>();
    }
    else
    {
        std::cerr << "Invalid mode. Choose i or d.\n";
        return 1;
    }

    return 0;
}