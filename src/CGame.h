/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <memory>
#include <vector>
#include "CGameSettings.h"
#include "CMap.h"
#include "CPacMan.h"
#include "CGhost.h"

/**
 * Class representing a single game
 */
class CGame {
  public:
    CGame()
    : m_ghosts{},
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
     * @param[in] Ghost Shared pointer to CDynamicObject (ghost) to be added
     */
    void add_ghost(const std::shared_ptr<CDynamicObject> & ghost);

    /**
     * Function handles updates after every round
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     */
    void update();

    /** @var Pointer to the main character */
    std::shared_ptr<CDynamicObject> m_pacman;

  private:
    /** @var A map on which the game is happening */
    CMap m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<std::shared_ptr<CGhost>> m_ghosts;
    /** @var A settings of a game */
    CGameSettings m_settings;

    /**
     * Function deletes inactive objects from m_ghosts
     *      This function will do NOTHING with pacman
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
     * Function that handles collision of two objects. Object with lower attack_power will lose one live and be
     *      respawned randomly on the map. If both objects have the same attack power, they will just swap positions
     * @param[in, out] first First object that collided
     * @param[in, out] second Second object that collided
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     *      This error should not occur
     */
    void collision(std::shared_ptr<CDynamicObject> & first, std::shared_ptr<CDynamicObject> second) const;

    /**
     * Swaps positions of two objects, not changing anything else
     * @param[in, out] first First object
     * @param[in, out] second Second object
     * @throws std::logic_error if field was not found on the map. This error should not occur
     */
    void swap_positions(const std::shared_ptr<CDynamicObject> & first,
                        const std::shared_ptr<CDynamicObject> & second) const;

    /**
     * Method that handles all operations necessary for moving one field further
     * @param[in, out] object Object, that should move
     */
    void move_one_field(std::shared_ptr<CDynamicObject> & object) const;

    /**
     * Method handles setting up a hunting, eg. when pacman can kill ghosts
     *      Assumes
     */
    void start_hunting();

    /**
     * Method handles ending hunting, eg. when pacman can no longer kill ghosts
     */
    void end_hunting();
};
