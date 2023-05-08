#include "CFunctionsDump.h"

using namespace std;

/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

CCommand CFunctionsDump::create_new_game(CApplication & application) {}

CCommand CFunctionsDump::go_down(CApplication & application) {
    return CCommand { "GO_DOWN", "Changes PacMan direction to down.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
        game->m_pacman->change_direction(EDirection::DOWN);
    } };
}

CCommand CFunctionsDump::go_left(CApplication & application) {
    return CCommand { "GO_LEFT", "Changes PacMan direction to left.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
                          game->m_pacman->change_direction(EDirection::LEFT);
                      } };
}

CCommand CFunctionsDump::go_up(CApplication & application) {
    return CCommand { "GO_UP", "Changes PacMan direction to up.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
                          game->m_pacman->change_direction(EDirection::UP);
                      } };
}

CCommand CFunctionsDump::go_right(CApplication & application) {
    return CCommand { "GO_RIGHT", "Changes PacMan direction to right.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
                          game->m_pacman->change_direction(EDirection::RIGHT);
                      } };
}

CCommand CFunctionsDump::print_help(const CApplication & application) const {
    return CCommand { "HELP", "Prints out help.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
                            interface->print_help();
                      } };
}

CCommand CFunctionsDump::quit(CApplication & application) {
    return CCommand { "QUIT", "Quit the application",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
                          interface->print_message("Thanks for playing.");
                          application.shut_down();
                      } };
}

CCommand CFunctionsDump::shoot(CApplication & application) {
    return CCommand { "SHOOT", "PacMan shoots from a gun.",
                      [ &application ] ( unique_ptr<CGame> & game, unique_ptr<CInterface> & interface ) {
        // TODO shooting
    } };
}
