/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CPOSITION_H
#define SEMESTRAL_CPOSITION_H

#include "EDirection.h"
#include <algorithm>

/**
 * Class representing position on the map
 */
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

    /**
     * Updates the position to a new one
     * @param new_x New x coordinate
     * @param new_y New y coordinate
     */
    void update(std::size_t new_x, std::size_t new_y);

  private:
    std::size_t m_X;
    std::size_t m_Y;
};


#endif //SEMESTRAL_CPOSITION_H
