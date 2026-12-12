//
// Created by Srinith on 12-12-2026.
//

#include "bits.h"

#include <bitset>
#include <ios>
#include <iostream>
#include <ostream>

#include "input.h"

constexpr int binaryBits{ 8 };

constexpr std::uint8_t read  { 0b0000'0100 };
constexpr std::uint8_t write { 0b0000'0010 };
constexpr std::uint8_t exec  { 0b0000'0001 };


void baseViewer(int number)
{
    std::cout << "Decimal: " << number << "\n";
    std::cout << "Hexa: " <<std::hex << number << "\n";
    std::cout << "Octal: " << std::oct << number << "\n";
    std::cout << "Binary:  " << std::bitset<binaryBits>(static_cast<unsigned int>(number))
             << '\n';
    std::dec;

}

void bitTrick(int number)
{
    if ((number & 1) == 0) {
        std::cout << "Even " << "\n";
    }
    else {
        std::cout << "Odd " << "\n";
    }

    if (number > 0 && ((number & (number - 1)) == 0)) {
        std::cout << "Power of 2 " << "\n";
    }
    else {
        std::cout << "Not a power of 2 " << "\n";
    }
}

void gFlag() {
    std::uint8_t perms{};

    std::cout << "\nInitial permissions: ";
    printPermissions(perms);


    perms |= read;
    perms |= write;

    std::cout << "After enabling read and write: ";
    printPermissions(perms);


    if ((perms & exec) != 0)
    {
        std::cout << "Execute permission is ON.\n";
    }
    else
    {
        std::cout << "Execute permission is OFF.\n";
    }

    perms &= static_cast<std::uint8_t>(~write);

    std::cout << "After disabling write: ";
    printPermissions(perms);

    // Flip execute
    perms ^= exec;

    std::cout << "After flipping execute: ";
    printPermissions(perms);
}



