//
// Created by Srinith on 12-12-2026.
//

#include "input.h"

#include <bitset>
#include <iostream>

double getValue(std::string_view prompt) {
    std::cout << prompt;
    double a{};
    std::cin >> a;
    return a;
}

char getOperator(std::string_view prompt) {
    std::cout << prompt;
    char op{};
    std::cin >> op;
    return op;
}

void printPermissions(std::uint8_t perms) {
    std::cout << std::bitset<8>(
        static_cast<unsigned int>(perms)) << '\n';
}

int getInt(std::string_view prompt) {
    std::cout << prompt;
    int a{};
    std::cin >> a;
    return a;
}
