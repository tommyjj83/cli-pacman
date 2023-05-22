/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#include <stdexcept>
#include "CCommandKeys.h"

using namespace std;

void CCommandKeys::initialize_default() {
    m_keys.clear();

    m_keys.emplace("GO_LEFT", 'a');
    m_keys.emplace("GO_RIGHT", 'd');
    m_keys.emplace("GO_UP", 'w');
    m_keys.emplace("GO_DOWN", 's');
    m_keys.emplace("QUIT", 'q');
    m_keys.emplace("START_GAME", 'n');
    m_keys.emplace("HELP", 'h');
    m_keys.emplace("PRINT_APPEARANCES", 'p');
    m_keys.emplace("PRINT_COMMANDS", 'c');

    m_commands.clear();

    m_commands.emplace('a', "GO_LEFT");
    m_commands.emplace('d', "GO_RIGHT");
    m_commands.emplace('w', "GO_UP");
    m_commands.emplace('s', "GO_DOWN");
    m_commands.emplace('q', "QUIT");
    m_commands.emplace('n', "START_GAME");
    m_commands.emplace('h', "HELP");
    m_commands.emplace('p', "PRINT_APPEARANCES");
    m_commands.emplace('c', "PRINT_COMMANDS");

    // This cannot change
    m_command_availability.emplace("GO_LEFT", make_pair(false, true));
    m_command_availability.emplace("GO_RIGHT", make_pair(false, true));
    m_command_availability.emplace("GO_UP", make_pair(false, true));
    m_command_availability.emplace("GO_DOWN", make_pair(false, true));
    m_command_availability.emplace("QUIT", make_pair(true, true));
    m_command_availability.emplace("START_GAME", make_pair(true, false));
    m_command_availability.emplace("HELP", make_pair(true, true));
    m_command_availability.emplace("PRINT_APPEARANCES", make_pair(true, true));
    m_command_availability.emplace("PRINT_COMMANDS", make_pair(true, true));
}


bool CCommandKeys::change_key(const std::string & command, char new_key) {
    auto itr_keys = m_keys.find(command);
    if (itr_keys == m_keys.end()) {
        throw invalid_argument("Command not found");
    }

    auto itr_commands = m_commands.find(new_key);
    if (itr_commands != m_commands.end()) {
        throw invalid_argument("Two commands cannot have the same key.");
    }

    // Here command exists and the key will not be duplicate

    itr_keys->second = new_key;

    m_commands.erase(itr_commands);
    m_commands.emplace(new_key, command);

    return true;
}


char CCommandKeys::get_key(const std::string & command) const {
    auto itr = m_keys.find(command);
    if (itr == m_keys.end()) {
        return '\0';
    }

    return itr->second;
}


std::string CCommandKeys::get_command(char key) const {
    auto itr = m_commands.find(key);
    if (itr == m_commands.end()) {
        return "";
    }

    return itr->second;
}


std::map<std::string, char>::const_iterator CCommandKeys::begin() const {
    return m_keys.begin();
}


std::map<std::string, char>::const_iterator CCommandKeys::end() const {
    return m_keys.end();
}


bool CCommandKeys::command_is_available(const string & command, bool game_is_on) const {
    auto itr = m_command_availability.find(command);

    if (itr == m_command_availability.end()) {
        return false;
    }

    return game_is_on ? itr->second.second : itr->second.first;
}