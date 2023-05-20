/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#pragma once

#include <map>
#include "CApplication.h"
#include "CCommand.h"

/**
 * This class stores all the commands
 */
class CFunctionsDump {
  public:
    static void go_left(const CGame & game);

    static void go_right(const CGame & game);

    static void go_up(const CGame & game);

    static void go_down(const CGame & game);

    static void quit(CApplication & application);

    static void new_game(CApplication & application);

    static void help(const CInterface & interface);

    static void print_appearances(const CInterface & interface);

    static void print_commands(const CInterface & interface);
};
