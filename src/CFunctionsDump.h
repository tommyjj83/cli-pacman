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
    static void go_left(const CGame & game);

    static void go_right(const CGame & game);

    static void go_up(const CGame & game);

    static void go_down(const CGame & game);

    static void quit(CApplication & application);

    static void start_game(CApplication & application);

    static void help(const CInterface & interface);

    static void print_appearances(const CInterface & interface);

    static void print_commands(const CInterface & interface);

    static void load_appearances(const CInterface & interface, CObjectsAppearance & appearance);

    static std::shared_ptr<CGame> load_map(const CInterface & interface, const CObjectsAppearance & appearance,
                                           const CGameSettings & settings);

    static std::shared_ptr<CGame> load_settings(const CInterface & interface);

    static void initialize_default(CGame & game, CInterface & interface);

    static void print_scoreboard(const CInterface & interface);
};
