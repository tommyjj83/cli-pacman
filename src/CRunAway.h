/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#pragma once

#include "CMove.h"

class CRunAway : public CMove {
  public:
    [[nodiscard]] std::unique_ptr<CMove> clone() const override {
        return std::make_unique<CRunAway>(*this);
    }

    /**
     * Determines new position of the character. This does not change the position, just suggests one.
     *      Object using this method will move away from Pacman in random direction other, than the direction leading to
     *      the shortest way to Pacman.
     *      Does not change the direction, just suggests next position.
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
        /** @var Stores, in which direction did it go to reach this field. */
        EDirection m_original_direction;
    };

    /**
     * Chooses one of the possible directions but the unwanted one
     * @param[in] unwanted_direction Direction which is not acceptable
     * @param[in] current_position Current position of the object
     * @param[in] map Map, on which is the object located
     * @returns One of the directions possible and acceptable, or EDirection::NONE if there is no such direction
     */
    static EDirection choose_different_direction(const EDirection & unwanted_direction,
                                                 const CPosition & current_position, const CMap & map) ;
};
