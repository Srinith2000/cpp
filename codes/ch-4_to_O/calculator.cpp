//
// Created by Srinith on 12-12-2026.
//

#include "calculator.h"
#include <iostream>

double add(double num1, double num2) {
    return num1 + num2;
}
double subtract(double num1, double num2) {
    return num1 - num2;
}
double multiply(double num1, double num2) {
    return num1 * num2;
}
double divide(double num1, double num2) {
    return num1 / num2;
}
int modulus(double num1, double num2) {
    int n1 {static_cast<int>(num1)};
    int n2 {static_cast<int>(num2)};
    return n1 % n2;
}