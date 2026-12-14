#ifndef PRINT_H
#define PRINT_H

#include <string_view>

void printStat(std::string_view label, int value);

void printStat(std::string_view label, long long value);

void printStat(std::string_view label, double value, int decimals = 2);

void printStat(std::string_view label, bool value) = delete;

#endif