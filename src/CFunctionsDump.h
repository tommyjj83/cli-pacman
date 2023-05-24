/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#pragma once

#include <map>
#include "CApplication.h"

/**
 * This class stores all the commands
 */
class CFunctionsDump {
  public:
    /**
     * Changes pacman direction to EDirection::LEFT
     * @param[out] pacman Pacman, on whom the operation should be performed
     */
    static void go_left(CPacMan & pacman);

    /**
     * Changes pacman direction to EDirection::RIGHT
     * @param[out] pacman Pacman, on whom the operation should be performed
     */
    static void go_right(CPacMan & pacman);

    /**
     * Changes pacman direction to EDirection::UP
     * @param[out] pacman Pacman, on whom the operation should be performed
     */
    static void go_up(CPacMan & pacman);

    /**
     * Changes pacman direction to EDirection::DOWN
     * @param[out] pacman Pacman, on whom the operation should be performed
     */
    static void go_down(CPacMan & pacman);

    /**
     * Stops the game/application, sets m_is_running = false
     * @param[out] application Application, on which the operation should be performed
     */
    static void quit(CApplication & application);

    /**
     * Starts the game, sets m_game_should_start = true,
     * @param[out] application Application, on which the operation should be performed
     */
    static void start_game(CApplication & application);

    /**
     * Will arrange printing out help
     * @param[in] interface CInterface object to be used for output
     */
    static void help(const CInterface & interface);

    /**
     * Will arrange printing out appearances
     * @param[in] interface CInterface object to be used for output
     */
    static void print_appearances(const CInterface & interface);

    /**
     * Will arrange printing out commands
     * @param[in] interface CInterface object to be used for output
     */
    static void print_commands(const CInterface & interface);

    /**
     * Will arrange loading objects appearances from configuration files
     * @param[in] interface CInterface object to be used for output
     * @param[out] appearance CObjectsAppearance object, which will be modified with new object appearances
     */
    static void load_appearances(const CInterface & interface, CObjectsAppearance & appearance);

    /**
     * Will arrange loading a map and creating a new game according to the map
     * @param[in] interface CInterface object to be used for communication with user
     * @param[in] appearance CObjectsAppearance object storing object appearances to be used while creating the game
     * @param[in] settings CGameSettings object storing settings, which should be used while creating the game
     * @returns Shared pointer to a new game created or nullptr if an error occurred
     */
    static std::shared_ptr<CGame> load_map(const CInterface & interface, const CObjectsAppearance & appearance,
                                           const CGameSettings & settings);

    /**
     * Will arrange loading settings, and creating a new game according to the new settings loaded
     * @param[in] interface CInterface object to be used for communication with user
     * @returns Shared pointer to new game created using newly loaded settings or nullptr if an error occurred
     */
    static std::shared_ptr<CGame> load_settings(const CInterface & interface);

    /**
     * Arranges default initialization of all configurable elements in the application, and creates a new game with
     *      default settings
     * @param[out] game Game, in which the new settings will be put and which will be newly recreated with default
     *      settings
     * @param[in, out] interface CInterface object used for communication with the user and storing new default elements
     */
    static void initialize_default(CGame & game, CInterface & interface);

    /**
     * Arranges printing out a scoreboard
     * @param[in] interface CInterface object to be used for output
     */
    static void print_scoreboard(const CInterface & interface);

    /**
     * Arranges printing out the settings
     * @param[in] interface CInterface object to be used for communication with user
     * @param[in] settings Settings to be printed
     */
    static void print_settings(const CInterface & interface, const CGameSettings & settings);
};
