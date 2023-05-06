/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_EDIRECTION_H
#define SEMESTRAL_EDIRECTION_H

#include <cstddef>

enum class EDirection {
    NONE = -1,
    UP = 0,
    RIGHT = 1,
    DOWN = 2,
    LEFT = 3,
};

constexpr const int DIRECTIONS = 4;

#endif //SEMESTRAL_EDIRECTION_H
