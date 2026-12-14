#ifndef CPP_STATS_H
#define CPP_STATS_H

#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>

#include "print.h"

template <typename T>
T myMin(T a, T b) {
    return a < b ? a : b;
}

template <typename T>
T myMax(T a, T b) {
    return a > b ? a : b;
}

template <typename T, typename U>
auto myMax(T a, U b) {
    return a > b ? a : b;
}

constexpr long long factorial(int n)
{
    if (n <= 1)
        return 1;

    return n * factorial(n - 1);
}

static_assert(factorial(5) == 120);
static_assert(factorial(4) == 24);
static_assert(factorial(0) == 1);

template <typename T, typename Sum>
void runStats() {
    Sum sum {0};
    int count {0};
    T min {};
    T max {};
    int evenCount {0};

    std::cout << "Enter numbers (q to finish): ";

    while (true) {
        std::string input {};
        if (!(std::cin >> input) || input == "q") {
            break;
        }

        std::istringstream ss {input};
        T number {};
        char extra {};
        if (!(ss >> number) || (ss >> extra)) {
            std::cout << "Invalid input\n";
            continue;
        }

        if (count == 0) {
            min = number;
            max = number;
        } else {
            min = myMin(min, number);
            max = myMax(max, number);
        }

        ++count;
        sum += number;

        if constexpr (std::is_same_v<T, int>) {
            if (number % 2 == 0)
                ++evenCount;
        }
    }

    if (count == 0) {
        std::cout << "No numbers entered\n";
        return;
    }

    double avg {static_cast<double>(sum) / count};

    printStat("Count:   ", count);
    printStat("Sum:     ", sum);
    printStat("Min:     ", min);
    printStat("Max:     ", max);
    printStat("Average: ", avg);

    if constexpr (std::is_same_v<T, int>) {
        printStat("Even:    ", evenCount);
    }
}

#endif //CPP_STATS_H