/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <algorithm>
#include "EDirection.h"

/**
 * Class representing position on the map
 */
class CPosition {
public:
    CPosition() = default;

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

        return *this;
    };

    ~CPosition() = default;

    /**
     * Changes position according to the direction
     * @param[in] direction Direction in which is the object moving
     * @returns This object
     */
    CPosition operator+= (const EDirection & direction);

    /**
     * Calculates position right next to the current one in the direction given
     * @param[in] direction Direction in which is the object moving
     * @returns New calculated position
     */
    CPosition operator+ (const EDirection & direction) const;

    /**
     * Determines, whether two positions are the same positions
     * @param[in] other The second position
     * @returns True, if the position is the same, false otherwise
     */
    bool operator== (const CPosition & other) const;

    /**
     * Determines, whether two positions are not the same positions
     * @param[in] other The second position
     * @returns True, if the position is NOT the same, false otherwise
     */
    bool operator!= (const CPosition & other) const;

    /**
     * Determines, which of two positions should be considered smaller
     *      Comparison is handled as comparison of two integers, where @m_x has higher priority
     * @param[in] other The second position to be compared
     * @returns True, if this position is smalled, false otherwise
     */
    bool operator< (const CPosition & other) const;

    /** @var vertical coordinate */
    std::size_t m_x;
    /** @var horizontal coordinate */
    std::size_t m_y;
};
