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
        throw runtime_error("EOF reached in the input stream");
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
                print_message("Command " + command + " is unfortunately not available at this stage.");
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
            print_message("Unknown command for: " + command);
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

    m_os << "Enter command:" << endl;
}


void CInterface::print_help() const {
    if (!m_os) {
        return;
    }

    m_os << "Options:" << endl;

    m_os << "\tNew game: " << m_command_keys.get_key("START_GAME") << endl;

    m_os << "\tPrint commands: " << m_command_keys.get_key("PRINT_COMMANDS") << endl;

    m_os << "\tEnd of game/application: " << m_command_keys.get_key("QUIT") << endl;
}


void CInterface::print_commands() const {
    if (!m_os) {
        return;
    }

    m_os << "Commands:" << endl;

    for (const auto & command : m_command_keys) {
        m_os << "\t" << command.first << " " << command.second << endl;
    }
}


void CInterface::print_appearances() const {
    if (!m_os) {
        return;
    }

    m_os << "Appearance of objects:" << endl;

    for (const auto & appearance : m_appearance) {
        m_os << "\t" << appearance.first << " '" << appearance.second << "'" << endl;
    }
}
