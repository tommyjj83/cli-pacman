/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <string>
#include <fstream>
#include "CFunctionsDump.h"
#include "CApplication.h"

using namespace std;

void CApplication::run() {
    m_game->create_game();

    m_interface->print_message("Welcome to Pacman\n");
    m_interface->print_message("Enter 'h' for help or for example 'n' for a new game and get ready to play!\n");

    while (m_is_running) {
        m_interface->print_prompt_message();

        vector<string> user_commands = m_interface->get_commands(false);

        // Here the commands should be valid and existing, which is checked by get_commands() function
        for (const string & command : user_commands) {
            execute_command(command);
        }

        if (m_game_should_start) {
            m_game_should_start = false;
            run_game();
        }
    }

    if (m_game != nullptr && m_game->m_pacman != nullptr && m_game->m_pacman->get_score() > 0) {
        m_interface->print_message("Save your score before you leave!\n");
        save_score();
    }
}


void CApplication::run_game() {
    bool game_command_was_inserted = false;

    while (m_is_running) {
        m_interface->print_message("\n");
        m_game->print(*m_interface);
        m_interface->print_message("Your current score: " + to_string(m_game->m_pacman->get_score()) + "\n");
        m_interface->print_prompt_message();

        vector<string> user_commands = m_interface->get_commands(true);
        // Here the commands should be valid and existing, which is checked by get_commands() function
        for (const string & command : user_commands) {
            if (command == "GO_LEFT" || command == "GO_UP" || command == "GO_RIGHT" || command == "GO_DOWN") {
                game_command_was_inserted = true;
            }

            execute_command(command);
        }

        // This works at two levels. If the QUIT command is executed, the game is quit, and QUIT need to te executed
        // again to make application shutdown
        if (!m_is_running) {
            m_is_running = true;
            break;
        }

        if (!game_command_was_inserted) {
            continue;
        }
        game_command_was_inserted = false;

        m_game->update();

        if (!m_game->there_is_a_coin()) {
            m_game->print(*m_interface);
            m_interface->print_message("Good job, all coins have been collected!\n");

            size_t last_score = m_game->m_pacman->get_score();
            m_game->create_game();
            m_game->m_pacman->set_score(last_score);

            m_interface->print_message("\nNew round begins!\n");
        } else if (!m_game->m_pacman->is_alive()) {     // If user dies
            m_interface->print_message("Unfortunately, you died. But don't be sad, save your score and try again!\n");
            save_score();
            m_game->create_game();  // The game is automatically regenerated
            m_is_running = false;
        }
    }

    m_is_running = true;    // The application should still be running
}


void CApplication::shut_down() {
    m_is_running = false;
}


void CApplication::play() {
    m_game_should_start = true;
}


bool CApplication::execute_command(const string & command) {
    if (command == "GO_LEFT") {
        CFunctionsDump::go_left(*m_game->m_pacman);

    } else if (command == "GO_RIGHT") {
        CFunctionsDump::go_right(*m_game->m_pacman);

    } else if (command == "GO_UP") {
        CFunctionsDump::go_up(*m_game->m_pacman);

    } else if (command == "GO_DOWN") {
        CFunctionsDump::go_down(*m_game->m_pacman);

    } else if (command == "QUIT") {
        CFunctionsDump::quit(*this);

    } else if (command == "START_GAME") {
        CFunctionsDump::start_game(*this);

    } else if (command == "HELP") {
        CFunctionsDump::help(*m_interface);

    } else if (command == "PRINT_APPEARANCES") {
        CFunctionsDump::print_appearances(*m_interface);
        m_interface->print_message("\n");

    } else if (command == "PRINT_COMMANDS") {
        CFunctionsDump::print_commands(*m_interface);
        m_interface->print_message("\n");

    } else if (command == "LOAD_APPEARANCES") {
        CFunctionsDump::load_appearances(*m_interface, m_interface->m_appearance);

    } else if (command == "LOAD_MAP") {
        shared_ptr<CGame> game = CFunctionsDump::load_map(*m_interface, m_interface->m_appearance,
                                                          m_game->get_settings());
        if (game != nullptr) {
            m_game = make_unique<CGame>(*game);
        }

    } else if (command == "LOAD_SETTINGS") {
        shared_ptr<CGame> game = CFunctionsDump::load_settings(*m_interface);
        if (game != nullptr) {
            m_game = make_unique<CGame>(*game);
        }

    } else if (command == "DEFAULT") {
        CFunctionsDump::initialize_default(*m_game, *m_interface);

    } else if (command == "PRINT_SCOREBOARD") {
        CFunctionsDump::print_scoreboard(*m_interface);
        m_interface->print_message("\n");

    } else if (command == "PRINT_SETTINGS") {
        CFunctionsDump::print_settings(*m_interface, m_game->get_settings());
        m_interface->print_message("\n");

    } else {
        return false;
    }

    return true;
}


void CApplication::save_score() const {
    ofstream output_file("scoreboard", ios::app);
    if (!output_file) {
        m_interface->print_message("Unfortunately the score cannot be saved.\n");
        return;
    }

    size_t score = m_game->m_pacman->get_score();

    m_interface->print_message("Enter your name or nickname:\n");
    string name = m_interface->read_line();
    while (name.empty()) {
        name = m_interface->read_line();
    }

    output_file << name << " " << score << endl;
}
