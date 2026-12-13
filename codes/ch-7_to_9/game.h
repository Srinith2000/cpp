//
// Created by Srinith on 14-12-2026.
//

#ifndef CPP_GAME_H
#define CPP_GAME_H
#include <string_view>

namespace Settings {
    inline constexpr int lives {6};
}
static_assert(Settings::lives > 0);
bool isGuessed(char c, std::string_view guesses);
void testIsGuessed();
void recordResult(bool won);
bool playGame();

#endif //CPP_GAME_H
