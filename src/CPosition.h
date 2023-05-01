/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CPOSITION_H
#define SEMESTRAL_CPOSITION_H

#include "EDirection.h"
#include <cstddef>
#include <algorithm>

class CPosition {
public:
    CPosition (size_t x, size_t y)
    :   m_X{x},
        m_Y{y} {}

    CPosition(const CPosition & other) {
        m_X = other.m_X;
        m_Y = other.m_Y;
    }

    CPosition & operator= (CPosition other) {
        std::swap(m_X, other.m_X);
        std::swap(m_Y, other.m_Y);
    };

    ~CPosition() = default;

    CPosition & update(const EDirection & direction);
    CPosition & update(std::size_t new_x, std::size_t new_y);

  private:
    std::size_t m_X;
    std::size_t m_Y;
};


#endif //SEMESTRAL_CPOSITION_H
