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
    CGame() = default;

    CGame(const CGame & other) = default;

    CGame & operator= (const CGame & other) = delete;

    ~CGame() = default;

    /**
     * Creates a new game. Builds a map, places ghosts and pacman on the map.
     *      If size of the map would be too small or too big, it reduces its size to minimum or maximum
     */
    void create_game();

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

    /**
     * Settings setter if new settings are necessary
     * @param[in] new_settings New settings to be set
     */
    void set_settings(const CGameSettings & new_settings);

    /**
     * Increases number of coins on the map by one
     */
    void increase_number_of_coins();

    /**
     * Method to determine, if there is a coin on the map.
     *      WARNING: m_number_of_coins does not change when a coin is picked, only says, how many of them were there
     *      when the game started! Do no use to check for end of the game!
     * @returns True, if m_number_of_coins > 0, false otherwise
     */
    [[nodiscard]] bool there_is_a_coin() const;

    /** @var Pointer to the main character */
    std::shared_ptr<CPacMan> m_pacman;

  private:
    /** @var A map on which the game is happening */
    CMap m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<std::shared_ptr<CGhost>> m_ghosts{};
    /** @var A settings of a game */
    CGameSettings m_settings;
    /** @var Number of coins on the map at the beginning of the game*/
    size_t m_number_of_coins = 0;
    /** @var Number of points, when the game should end, because all coins were picked */
    size_t point_target = 0;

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

    /**
     * Creates a map of given size
     *      If size of the map would be too small or too big, it reduces its size to minimum or maximum
     * @param[in] width Width of the map
     * @param[in] height Height of the map
     * @returns New map created
     */
    [[nodiscard]] static CMap create_map(size_t width, size_t height);

    /**
     * Clears inner part of the map, eg. all fields inside the map will be accessible
     * @param[out] map Map, which inner part should be cleared
     */
    static void clear_map(CMap & map);

    /**
     * Determines, whether the position given touches any wall in the row above, by whole side or even by corner.
     *      Assumes, that map is surrounded by walls and these walls are NOT considered
     * @param[in] map CMap object in which this should be determined
     * @param[in] position Position which should be checked.
     *      It's expected, that the value is inside the inner part of the map
     * @returns True, if wall on position_in_row touches a wall above, false otherwise
     */
    static bool touches_wall_above(const CMap & map, const CPosition & position);
};
