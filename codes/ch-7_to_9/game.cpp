//
// Created by Srinith on 14-12-2026.
//

#include "game.h"

#include "words.h"
#include "input.h"

#include <iostream>
#include <string>
#include <cassert>

bool isGuessed(char c, std::string_view guesses) {
    for (std::size_t i = 0; i < guesses.length(); ++i) {
        if (guesses[i] == c) {
            return true;
        }
    }
    return false;

}

void testIsGuessed() {
    assert(isGuessed('a',"abc"));
    assert(isGuessed('b',"abc"));
    assert(isGuessed('c',"abc"));

    assert(!isGuessed('d',"abc"));
    assert(!isGuessed('e',"abc"));
    assert(!isGuessed('f',"abc"));
}

void recordResult(bool won) {
    static int gamesPlayed {0};
    static int gamesWon {0};
    ++gamesPlayed;
    if (won)
        ++gamesWon;
    std::cout << "\n========== STATISTICS ==========\n";

    std::cout << "Games played: " << gamesPlayed << '\n';
    std::cout << "Games won: " << gamesWon << '\n';

    std::cout << "Games lost: "
              << gamesPlayed - gamesWon << '\n';

    std::cout << "================================\n";
}

bool playGame() {

    std::string_view word {wordList::pickWord()};
    std::string guesses {};
    std::string wrongGuesses {};

    int lives {Settings::lives};

    bool won {false};

    while (lives > 0) {
        std::cout << "\nWord: ";

        for (std::size_t i = 0; i < word.length(); ++i) {
            if (isGuessed(word[i], guesses)) {
                std::cout << word[i] << ' ';
            }
            else {
                std::cout << "_ ";
            }
        }

        std::cout << "\nWrong guesses: ";
        for (std::size_t i = 0; i < wrongGuesses.length(); ++i) {
            std::cout << wrongGuesses[i] << ' ';
        }
        std::cout << "\nLives left: " << lives << '\n';

        char guess {getLetter()};

        if (guess == '\0') {
            std::cout << "Input ended. Exiting the game.\n";
            return false;
        }

        if (isGuessed(guess, guesses)) {
            std::cout << "Letter already guessed!\n";
            continue;
        }

        guesses += guess;

        if (isGuessed(guess,word)) {
            std::cout << "Letter guessed!\n";
        }
        else {
            std::cout << "Wrong guess!\n";
            wrongGuesses += guess;
            --lives;
        }

        won = true;
        for (std::size_t i = 0; i < word.length(); ++i) {
            if (!isGuessed(word[i], guesses)) {
                won = false;
                break;
            }
        }
        if (won) {
            break;
        }
    }

    if (won) {
        std::cout << "Congratulations, you won!\n";
    }
    else {
        std::cout << "Game Over!, you lost!\n";
    }
    std::cout << "Word: " << word << '\n';

    return won;
}