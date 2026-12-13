#include "game.h"

#include <iostream>
#include <limits>
#include <cctype>
int main() {
    testIsGuessed();

    std::cout << "Welcome to Hangman!\n";
    char playAgain{'y'};
    do {
        bool won{playGame()};
        if (!std::cin) {
            break;
        }
        recordResult(won);
        std::cout << "\nPlay again? (y/n): ";

        if (!(std::cin >> playAgain))
        {
            break;
        }

        // Ignore the rest of the input line.
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        playAgain = static_cast<char>(
            std::tolower(static_cast<unsigned char>(playAgain))
        );

        while (playAgain != 'y' && playAgain != 'n')
        {
            std::cout << "Please enter y or n: ";

            if (!(std::cin >> playAgain))
            {
                return 0;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            playAgain = static_cast<char>(
                std::tolower(static_cast<unsigned char>(playAgain))
            );
        }
    }while (playAgain == 'y');

    std::cout << "\nThanks for playing Hangman!\n";

    return 0;


}