//
// Created by Srinith on 12-12-2026.
//

#ifndef CPP_INPUT_H
#define CPP_INPUT_H
#include <cstdint>
#include <string_view>

double getValue(std::string_view prompt);
char getOperator(std::string_view prompt);
void printPermissions(std::uint8_t perms);
int getInt(std::string_view prompt);
#endif //CPP_INPUT_H
