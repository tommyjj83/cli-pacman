/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <map>
#include <memory>
#include "CGame.h"
#include "CInterface.h"
#include "CCommand.h"

/**
 * Class responsible for the run of the application.
 */
class CApplication {
  public:
    CApplication() = default;

    CApplication(const CApplication & other) = delete;

    CApplication & operator= (const CApplication & other) = delete;

    ~CApplication() = default;

    /**
     * Takes care of operation of the application. Handles commands and the application itself.
     */
    void run();

    /**
     * Handles running of the game. Executes commands and controls the game
     */
    void run_game();

    /**
     * Turns the application down
     */
    void shut_down();

  private:
    /** @var This object is responsible for the communication with the player */
    std::unique_ptr<CInterface> m_interface;
    /** @var This object covers the game and its aspects. See @CGame */
    std::unique_ptr<CGame> m_game;
    /** @var Signalizes if the application should be running */
    bool m_is_running = true;

    /**
     * Initializes the application, sets up commands, and objects appearance.
     */
    void init();

    /**
     * This method executes given command. It does not check, whether this command should be executed
     * @param[in] command Name of the command to be executed
     * @returns True, if command was found, false otherwise
     */
    bool execute_command(const std::string & command);
};
