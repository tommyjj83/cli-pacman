/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <map>
#include <memory>
#include "CGame.h"
#include "CInterface.h"
#include "CReadConfiguration.h"

/**
 * Class responsible for the run of the application.
 */
class CApplication {
  public:
    explicit CApplication(const CInterface & interface)
    :   m_interface{std::make_unique<CInterface>(interface)},
        m_game{std::make_unique<CGame>(CGame{})} {}

    CApplication(const CApplication & other) = delete;

    CApplication & operator= (const CApplication & other) = delete;

    ~CApplication() = default;

    /**
     * Takes care of operation of the application. Handles commands and the application itself.
     */
    void run();

    /**
     * Turns the application down
     */
    void shut_down();

    /**
     * Sets flag m_game_should_start to true. Game will start after this is run.
     */
    void play();

  private:
    /** @var This object is responsible for the communication with the player */
    std::unique_ptr<CInterface> m_interface;
    /** @var This object covers the game and its aspects. See @CGame */
    std::unique_ptr<CGame> m_game;
    /** @var Signalizes, if the application should be running */
    bool m_is_running = true;
    /** @var Signalizes, if the game should start. It's not used for shutting down the game. */
    bool m_game_should_start = false;
    /** @var Object used to read user configuration */
    CReadConfiguration m_configuration_reader{};

    /**
     * Handles running of the game. Executes commands and controls the game
     */
    void run_game();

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
