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
#include "CInterface.h"

/**
 * Class representing a single game
 */
class CGame {
  public:
    CGame()
    : m_ghosts{},
      m_pacman{},
      m_map{} {};

    CGame(const CGame & other) = default;

    CGame & operator= (const CGame & other) = delete;

    ~CGame() = default;

    /**
     * Prints out the game state
     * @param[in] interface Interface using which the game will be printed
     */
    void print(const CInterface & interface) const;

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
    void add_ghost(const std::shared_ptr<CGhost> & ghost);

    /**
     * Function handles updates after every round
     * @throws std::logic_error if field was not found on the map in CGame::swap_positions().
     */
    void update();

    /** @var Pointer to the main character */
    std::shared_ptr<CPacMan> m_pacman;

  private:
    /** @var A map on which the game is happening */
    CMap m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<std::shared_ptr<CGhost>> m_ghosts;
    /** @var A settings of a game */
    CGameSettings m_settings;

    /**
     * Function deletes inactive objects from m_ghosts. This function won't do anything with pacman
     */
    void delete_inactive();

    /**
     * Function that handles picking up items
     */
    void pick_items();

    /**
     * Function that handles objects new positions after every round
     */
    void update_positions();

    /**
     * Swaps positions of two ghosts, not changing anything else
     * @param[in, out] first First ghost
     * @param[in, out] second Second ghost
     */
    void swap_positions(const std::shared_ptr<CGhost> & first, const std::shared_ptr<CGhost> & second) const;

    /**
     * Method handles setting up a hunting, eg. when pacman can kill ghosts
     *      Assumes
     */
    void start_hunting() const;

    /**
     * Method handles ending hunting, eg. when pacman can no longer kill ghosts
     */
    void end_hunting() const;

    /**
     * Gets ghost at given position
     * @param[in] position Position, on which the ghost should be found
     * @returns Shared pointer to the ghost on given position or nullptr if no ghost on given position was found
     */
    [[nodiscard]] std::shared_ptr<CGhost> get_ghost_with_position(const CPosition & position) const;

    /**
     * This method handles, when pacman collides with a ghost. This function assumes, that both ghost and a pacman
     *      are on the same field
     */
    void pacman_collision() const;
};
