/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#pragma once

#include "CMove.h"

/**
 * Derived class from CMove, implements algorithm to escape pacman
 */
class CRunAway : public CMove {
  public:
    [[nodiscard]] std::unique_ptr<CMove> clone() const override {
        return std::make_unique<CRunAway>(*this);
    }

    /**
     * Determines new position of the character. This does not change the position, just suggests one.
     *      Object using this method will move away from Pacman in random direction other, than the direction leading to
     *      the shortest way to Pacman.
     * @param[in] starting_position Current position of the object, which new position should be determined
     * @param[in] direction Current direction of the object
     * @param[in] pacman_position Current position of PacMan
     * @param[in] map Map, on which is the game happening
     * @returns Suggested new position of the object
     */
    [[nodiscard]] CPosition move(const CPosition & starting_position, const EDirection & current_direction,
                   const CPosition & pacman_position, const CMap & map) const override;

  private:
    /**
     * Helping struct for the algorithm implemented inside move()
     */
    struct CNode {
        CNode(const CPosition& position, const EDirection & direction)
                :   m_position{position},
                    m_original_direction{direction} {}

        /** @var Stores position of a field */
        CPosition m_position;
        /** @var Stores, in which direction should the object go to reach this field. */
        EDirection m_original_direction;
    };
};
