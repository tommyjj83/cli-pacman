/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <string>
#include "CFunctionsDump.h"
#include "CApplication.h"

using namespace std;

void CApplication::run() {
    m_game->create_game();

    m_interface->print_message("Vítejte ve hře Pacman.\nZadejte příkazy, případně 'h' pro nápovědu:");

    while (m_is_running) {
        std::vector<string> user_commands = m_interface->get_commands(false);

        // Here the commands should be valid and existing, which is checked by get_commands() function
        for (const string & command : user_commands) {
            execute_command(command);
        }

        if (m_game_should_start) {
            run_game();
            m_game_should_start = false;
        }
    }
}


void CApplication::run_game() {
    while (true) {
        m_game->print(*m_interface);
        m_interface->print_prompt_message();

        std::vector<string> user_commands = m_interface->get_commands(true);

        // Here the commands should be valid and existing, which is checked by get_commands() function
        for (const string & command : user_commands) {
            execute_command(command);
        }

        m_game->update();

        // This works at two levels. If the QUIT command is executed, the game is quit, and QUIT need to te executed again
        // to make application shutdown
        if (!m_is_running) {
            m_is_running = true;
            break;
        }
    }
}


void CApplication::shut_down() {
    m_is_running = false;
}


void CApplication::play() {
    m_game_should_start = true;
}


bool CApplication::execute_command(const string & command) {
    if (command == "GO_LEFT") {
        CFunctionsDump::go_left(*m_game);
    } else if (command == "GO_RIGHT") {
        CFunctionsDump::go_right(*m_game);
    } else if (command == "GO_UP") {
        CFunctionsDump::go_up(*m_game);
    } else if (command == "GO_DOWN") {
        CFunctionsDump::go_down(*m_game);
    } else if (command == "QUIT") {
        CFunctionsDump::quit(*this);
    } else if (command == "START_GAME") {
        CFunctionsDump::start_game(*this);
    } else if (command == "HELP") {
        CFunctionsDump::help(*m_interface);
    } else if (command == "PRINT_APPEARANCES") {
        CFunctionsDump::print_appearances(*m_interface);
    } else if (command == "PRINT_COMMANDS") {
        CFunctionsDump::print_commands(*m_interface);
    } else {
        return false;
    }

    return true;
}
