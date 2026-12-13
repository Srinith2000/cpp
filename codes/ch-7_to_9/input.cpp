#include "input.h"

#include <iostream>
#include <limits>
#include <cctype>

char getLetter()
{
    while (true)
    {
        std::cout << "Guess a letter: ";

        char letter{};

        if (!(std::cin >> letter))
        {
            return '\0';
        }

        // Ignore remaining characters on the line.
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        // Check whether the input is an alphabetic character.
        if (!std::isalpha(static_cast<unsigned char>(letter)))
        {
            std::cout << "Invalid input! Please enter a letter.\n";
            continue;
        }

        // Convert uppercase to lowercase.
        letter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(letter))
        );

        return letter;
    }
}