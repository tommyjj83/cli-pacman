/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#pragma once

#include "CPosition.h"
#include "CMap.h"

/**
 * Class that handles moving of objects. This is a base class, from which there can be some derived classes implementing
 * various ways of moving strategies
 */
class CMove {
  public:
    CMove() = default;

    CMove(const CMove & other) = default;

    CMove & operator= (const CMove & other) = delete;

    virtual ~CMove() = default;

    [[nodiscard]] virtual std::unique_ptr<CMove> clone() const = 0;

    /**
     * Determines new position of the character. This does not change the position, just suggests one.
     * @param[in] current_position Current position of the object, which new position should be determined
     * @param[in] current_direction Current direction of the object
     * @param[in] pacman_position Current position of PacMan
     * @param[in] map Map, on which is the game happening
     * @returns Suggested new position of the object, or @current_position, if there in not possible way
     */
    [[nodiscard]] virtual CPosition move(const CPosition & current_position, const EDirection & current_direction,
                           const CPosition & pacman_position, const CMap & map) const = 0;


    /**
     * Chooses a random moving mode
     * @returns Shared pointer to randomly chosen moving mode
     */
    static std::shared_ptr<CMove> choose_random_moving_mode();

  protected:
    /**
     * Determines possible directions, in which can the object continue moving
     * @param[in] position Current position of the object
     * @param[in] map Map, on which is the object located
     * @returns Vector of possible directions, if there is no possible direction, empty vector is returned
     */
    [[nodiscard]] static std::vector<EDirection> get_possible_directions(const CPosition & position, const CMap & map);

    /**
     * Chooses one of the possible directions but the unwanted one
     * @param[in] unwanted_direction Direction which is not acceptable
     * @param[in] current_position Current position of the object
     * @param[in] map Map, on which is the object located
     * @returns One of the directions possible and acceptable, or EDirection::NONE if there is no such direction
     */
    static EDirection choose_different_direction(const EDirection & unwanted_direction,
                                                 const CPosition & current_position, const CMap & map);
};
