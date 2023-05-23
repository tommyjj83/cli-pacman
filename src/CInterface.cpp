/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include <sstream>
#include <iomanip>
#include "CInterface.h"

using namespace std;

string CInterface::read_line() const {
    if (!m_is) {
        return "";
    }

    string line;

    getline(m_is, line);

    trim_line(line);

    return line;
}


vector<string> CInterface::get_commands(bool game_is_on) const {
    vector<string> commands;

    while (true) {
        string line = read_line();

        if (line.empty()) {
            continue;
        }

        vector<char> command_keys = parse_line(line);

        for (char key : command_keys) {
            string command = m_command_keys.get_command(key);

            // If command was not found
            if (command.empty()) {
                print_message("Command for '" + string{key} + "' not found.");
                continue;
            }

            // If the command isn't available in this state of the application
            if (!m_command_keys.command_is_available(command, game_is_on)) {
                print_message("Command " + command + " not available in this state.");
                continue;
            }

            // Everything is OK
            commands.push_back(command);
        }

        // Reads just one line of commands
        break;
    }

    return commands;
}


void CInterface::trim_line(std::string & line) {
    size_t first_letter = line.find_first_not_of(" \t\n");
    if (first_letter == string::npos) {
        line = "";
        return;
    }

    size_t last_letter = line.find_last_not_of(" \t\n");

    line = line.substr(first_letter, last_letter - first_letter + 1);
}


vector<char> CInterface::parse_line(const std::string & line) const {
    istringstream iss{line};
    vector<char> to_return;

    string command;
    while (!iss.eof()) {
        iss >> command;

        // Check, if length is valid, if so add it to the vector
        if (command.length() > 1) {
            print_message("Unknown key: " + command);
            continue;
        }

        to_return.push_back(command[0]);    // I know that the length of the string is 1
    }

    return to_return;
}


void CInterface::print_message(const std::string & message) const {
    if (!m_os) {
        return;
    }

    m_os << message << endl;
}


void CInterface::print_prompt_message() const {
    if (!m_os) {
        return;
    }

    m_os << "Zadej další příkazy:" << endl;
}


void CInterface::print_help() const {
    if (!m_os) {
        return;
    }

    m_os << "Možnosti:" << endl;

    m_os << "\tVypiš vzhled věcí a postav: " << m_command_keys.get_key("PRINT_APPEARANCES") << endl;

    m_os << "\tVypiš příkazy: " << m_command_keys.get_key("PRINT_COMMANDS") << endl;

    m_os << "\tKonec hry/aplikace: " << m_command_keys.get_key("QUIT") << endl;
}


void CInterface::print_commands() const {
    if (!m_os) {
        return;
    }

    m_os << "Jednotlivé příkazy:" << endl;

    for (const auto & command : m_command_keys) {
        m_os << "\t" << command.first << " " << command.second << endl;
    }
}


void CInterface::print_appearances() const {
    if (!m_os) {
        return;
    }

    m_os << "Vzhled jednotlivých objektů:" << endl;

    for (const auto & appearance : m_appearance) {
        m_os << "\t" << appearance.first << " '" << appearance.second << "'" << endl;
    }
}

void CInterface::print_settings(const CGameSettings & settings) const {
    m_os << "Nastavení: " << endl;
    m_os << "\tNormal ghost speed: " << setprecision(3) << settings.ghost_speed << endl;
    m_os << "\tVulnerable ghost speed: " << setprecision(3) << settings.vulnerable_ghost_speed << endl;
    m_os << "\tNormal pacman speed: " << setprecision(3) << settings.pacman_speed << endl;
    m_os << "\tHunting pacman speed: " << setprecision(3) << settings.hunting_pacman_speed << endl;
    m_os << "\tHunting time: " << settings.hunting_time << endl;
    m_os << "\tObjects time to live: " << settings.objects_ttl << endl;
}
