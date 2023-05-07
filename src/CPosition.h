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
    :   m_x{x},
        m_y{y} {}

    CPosition(const CPosition & other) {
        m_x = other.m_x;
        m_y = other.m_y;
    }

    CPosition & operator= (CPosition other) {
        std::swap(m_x, other.m_x);
        std::swap(m_y, other.m_y);
    };

    ~CPosition() = default;

    CPosition operator+ (const EDirection & direction);

    /**
     * Updates the position to a new one
     * @param new_x New x coordinate
     * @param new_y New y coordinate
     */
    void update(std::size_t new_x, std::size_t new_y);

    /** @var vertical coordinate */
    std::size_t m_x;
    /** @var horizontal coordinate */
    std::size_t m_y;
};


#endif //SEMESTRAL_CPOSITION_H
