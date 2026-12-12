#include <iostream>

#include "bits.h"
#include "input.h"
#include "calculator.h"


int main()
{
    double num1 {getValue("Enter a number: ")};
    char op {getOperator("Enter an operator (+,-,*,/,%): ")};
    double num2 {getValue("Enter a number: ")};
    if (op == '+') {
        std::cout << num1 << " + " << num2 << " = " << add(num1,num2) << "\n";
    }
    else if (op == '-') {
        std::cout << num1 << " - " << num2 << " = " << subtract(num1,num2) << "\n";
    }
    else if (op == '*') {
        std::cout << num1 << " * " << num2 << " = " << multiply(num1,num2) << "\n";
    }
    else if (op == '/') {
        if (num2 == 0) {
            std::cout << "Division by zero is invalid.\n";
        }
        else {
            std::cout << num1 << " / " << num2 << " = " << divide(num1,num2) << "\n";
        }
    }
    else if (op == '%') {
        if (static_cast<int>(num2) == 0)
        {
            std::cout << "Error: Modulo by zero!\n";
        }
        else {
            std::cout << num1 << " % " << num2 << " = " << modulus(num1,num2) << "\n";
        }
    }
    else {
        std::cout << "Invalid operator.\n";
    }

    int num{getInt("Enter a number: ")};

    baseViewer(num);
    bitTrick(num);
    gFlag();


    return 0;
}