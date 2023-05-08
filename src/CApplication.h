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
     * Takes care of operation of the application. Handles commands and the game itself.
     */
    void run();

    /**
     * Turns the application down
     */
    void shut_down();

  private:
    /** @var This object is responsible for the communication with the player */
    std::unique_ptr<CInterface> m_interface;
    /** @var This object covers the game and its aspects. See @CGame */
    std::unique_ptr<CGame> m_game;
    /** @var Stores all possible commands available for the player */
    std::map<std::string, CCommand> m_commands;
    /** @var Signalizes if the application should be running */
    bool m_is_running = true;

    /**
     * Initializes the application, sets up commands, and objects appearance.
     */
    void init();

    /**
     * Adds a given command to the application
     * @param[in] command Command, containing the functionality to be added
     * @returns True, if addition was successful, false otherwise
     */
    bool add_command(const CCommand & command);
};
