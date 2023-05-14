/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#pragma once

#include "CMove.h"

/**
 * Derived class from CMove, implementing simple moving method, where object just goes straight until it hits the wall
 */
class CGoStraight : public CMove {
  public:
    [[nodiscard]] std::unique_ptr<CMove> clone() const override {
        return std::make_unique<CGoStraight>(*this);
    }

    /**
     * Determines new position of the character. This does not change the position, just suggests one.
     *      Object using this method will move forward until it hits the wall. When it does so, it chooses one of the
     *      possible ways to continue. Does not change the direction, just suggests next position.
     * @param[in] current_position Current position of the object, which new position should be determined
     * @param[in] direction Current direction of the object
     * @param[in] pacman_position Current position of PacMan
     * @param[in] map Map, on which is the game happening
     * @returns Suggested new position of the object, or @current_position, if there in not possible way
     */
    [[nodiscard]] CPosition move(const CPosition & current_position, const EDirection & direction,
                                 const CPosition & pacman_position, const CMap & map) const override;
};
