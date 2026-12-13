//
// Created by Srinith on 14-12-2026.
//

#include "words.h"

#include <cassert>

#include "random.h"

namespace wordList {
    std::string_view pickWord() {
        int choice{Random::get(0,9)};
        std::string_view word{};

        switch (choice) {
            case 0:
                word = "apple";
                break;

            case 1:
                word = "banana";
                break;

            case 2:
                word = "computer";
                break;

            case 3:
                word = "programming";
                break;

            case 4:
                word = "elephant";
                break;

            case 5:
                word = "keyboard";
                break;

            case 6:
                word = "mountain";
                break;

            case 7:
                word = "chocolate";
                break;

            case 8:
                word = "developer";
                break;

            case 9:
                word = "hangman";
                break;

            default:
                word = "apple";
                break;
        }
        assert(!word.empty());
        return word;
    }
}
