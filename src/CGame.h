/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <memory>
#include <vector>
#include "CMap.h"
#include "CDynamicObject.h"
#include "CPacMan.h"

/**
 * Class representing a single game
 */
class CGame {
  public:
    CGame()
    :   m_moving_objects{},
        m_pacman{},
        m_map{} {};

    CGame(const CGame & other) = delete;

    CGame & operator= (const CGame & other) = delete;

    ~CGame() = default;

    /**
     * Map getter
     * @returns Returns m_map
     */
    [[nodiscard]] const CMap & get_map() const;

    /**
     * Map setter
     * @param[in] new_map New map to be assigned
     */
    void set_map(const CMap & new_map);

    /**
     * Adds a moving object into the game
     * @param[in] object Shared pointer to CDynamicObject object to be added
     */
    void add_moving_object(std::shared_ptr<CDynamicObject> object);

    /**
     * Function handles updates after every round
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     */
    void update();

    /** @var Pointer to the main character */
    std::shared_ptr<CPacMan> m_pacman;

  private:
    /** @var A map on which the game is happening */
    std::unique_ptr<CMap> m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<std::shared_ptr<CDynamicObject>> m_moving_objects;

    /**
     * Function deletes inactive objects from @m_moving_objects
     */
    void delete_inactive();

    /**
     * Function that handles picking up items
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     */
    void pick_items();

    /**
     * Function that handles objects new positions after every round
     */
    void update_positions();

    /**
     * Function that handles collision of two objects
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     * This error should not occur
     */
    void collision(CDynamicObject & first, CDynamicObject & second) const;

    /**
     * Swaps positions of two objects, not changing anything else
     * @param[in, out] first First object
     * @param[in, out] second Second object
     * @throws std::logic_error if field was not found on the map. This error should not occur
     */
    void swap_positions(CDynamicObject & first, CDynamicObject & second) const;
};
