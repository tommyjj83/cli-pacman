/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#pragma once

#include "CMove.h"

/**
 * Derived class from CMove, implementing hunting algorithm to find shortest path to get to Pacman
 */
class CHuntPacman : public CMove {
  public:
    [[nodiscard]] std::unique_ptr<CMove> clone() const override {
        return std::make_unique<CHuntPacman>(*this);
    }

    /**
     * Determines new position of the character. This does not change the position, just suggests one.
     *      Object using this method will move the shortest way, which leads to Pacman.
     *      Does not change the direction, just suggests next position.
     * @param[in] current_position Current position of the object, which new position should be determined
     * @param[in] direction Current direction of the object
     * @param[in] pacman_position Current position of PacMan
     * @param[in] map Map, on which is the game happening
     * @throws std::logic_error If Pacman is unreachable by the object
     * @returns Suggested new position of the object
     */
    [[nodiscard]] CPosition move(const CPosition & current_position, const EDirection & current_direction, const CPosition & pacman_position,
                   const CMap & map) const override;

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
        /** @var Stores, in which direction did it go to reach this field. */
        EDirection m_original_direction;
    };
};

