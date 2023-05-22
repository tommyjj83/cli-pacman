#include "CFunctionsDump.h"

using namespace std;

/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */


void CFunctionsDump::go_left(const CGame & game) {
    game.m_pacman->change_direction(EDirection::LEFT);
}


void CFunctionsDump::go_right(const CGame & game) {
    game.m_pacman->change_direction(EDirection::RIGHT);
}


void CFunctionsDump::go_up(const CGame & game) {
    game.m_pacman->change_direction(EDirection::UP);
}


void CFunctionsDump::go_down(const CGame & game) {
    game.m_pacman->change_direction(EDirection::DOWN);
}


void CFunctionsDump::quit(CApplication & application) {
    application.shut_down();
}


void CFunctionsDump::start_game(CApplication & application) {
    application.play();
}


void CFunctionsDump::help(const CInterface & interface) {
    interface.print_help();
}


void CFunctionsDump::print_appearances(const CInterface & interface) {
    interface.print_appearances();
}


void CFunctionsDump::print_commands(const CInterface & interface) {
    interface.print_commands();
}
