/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#pragma once

#include "CApplication.h"
#include "CCommand.h"

class CFunctionsDump {
    /**
     * Creates a new game of PacMan
     * @param application Application, in which the PacMan will be running
     * @returns Executable command with this functionality
     */
    CCommand create_new_game(CApplication & application);

    /**
     * Print out help for the game
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand print_help(const CApplication & application) const;

    /**
     * PacMan changes direction to left
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand go_left(CApplication & application);

    /**
     * PacMan changes direction to right
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand go_right(CApplication & application);

    /**
     * PacMan changes direction to up
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand go_up(CApplication & application);

    /**
     * PacMan changes direction to down
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand go_down(CApplication & application);

    /**
     * PacMan shoots if he has a gun
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand shoot(CApplication & application);

    /**
     * Quits from the application
     * @param application Application, in which the PacMan is running
     * @returns Executable command with this functionality
     */
    CCommand quit(CApplication & application);
};
