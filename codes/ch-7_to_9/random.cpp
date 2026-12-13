//
// Created by Srinith on 14-12-2026.
//

#include "random.h"

namespace Random {
    int get(int min, int max) {
        static std::mt19937 mt{
            std::random_device{}()
        };
        std::uniform_int_distribution<int> distribution{min, max};
        return distribution(mt);
    }
}
