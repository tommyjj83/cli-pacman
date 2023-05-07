/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CAPPLICATION_H
#define SEMESTRAL_CAPPLICATION_H

#include "CGame.h"
#include "CInterface.h"
#include "CCommand.h"
#include "ECommands.h"
#include <memory>
#include <map>

/**
 * Class responsible for the run of the application.
 */
class CApplication {
  public:
    CApplication() = default;
    CApplication(const CApplication & other) = default;
    CApplication & operator= (const CApplication & other) = delete;
    ~CApplication() = default;

    /**
     * Takes care of operation of the application. Handles commands and the game itself.
     */
    void run();

private:
    /** @var This object is responsible for the communication with the player */
    CInterface interface;
    /** @var This object covers the game and its aspects. See @CGame */
    std::unique_ptr<CGame> m_game;
    /** @var Stores all possible commands available for the player */
    std::map<ECommands, CCommand> m_commands;
    /** @var Stores appearance of objects */
    CObjectsAppearance m_appearance;

    /**
     * Initializes the application, sets up commands, and objects appearance.
     */
    void init();
};


#endif //SEMESTRAL_CAPPLICATION_H
