/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#include <stdexcept>
#include <algorithm>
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
    m_keys.emplace("LOAD_APPEARANCES", '1');
    m_keys.emplace("LOAD_MAP", '2');
    m_keys.emplace("LOAD_SETTINGS", '3');
    m_keys.emplace("DEFAULT", 'r');
    m_keys.emplace("PRINT_SCOREBOARD", 'm');
    m_keys.emplace("PRINT_SETTINGS", 'o');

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
    m_commands.emplace('1', "LOAD_APPEARANCES");
    m_commands.emplace('2', "LOAD_MAP");
    m_commands.emplace('3', "LOAD_SETTINGS");
    m_commands.emplace('r', "DEFAULT");
    m_commands.emplace('m', "PRINT_SCOREBOARD");
    m_commands.emplace('o', "PRINT_SETTINGS");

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
    m_command_availability.emplace("LOAD_APPEARANCES", make_pair(true, false));
    m_command_availability.emplace("LOAD_MAP", make_pair(true, false));
    m_command_availability.emplace("LOAD_SETTINGS", make_pair(true, false));
    m_command_availability.emplace("DEFAULT", make_pair(true, false));
    m_command_availability.emplace("PRINT_SCOREBOARD", make_pair(true, false));
    m_command_availability.emplace("PRINT_SETTINGS", make_pair(true, true));
}


[[maybe_unused]] bool CCommandKeys::change_key(const string & command, char new_key) {
    string to_change = command;
    transform(to_change.begin(), to_change.end(), to_change.begin(), ::toupper);

    // Is there even this command
    auto itr_keys = m_keys.find(to_change);
    if (itr_keys == m_keys.end()) {
        throw invalid_argument("Command not found");
    }

    // Wouldn't there be a second command with the same key?
    auto itr_commands = m_commands.find(new_key);
    if (itr_commands != m_commands.end()) {
        throw invalid_argument("Two commands cannot have the same key.");
    }

    // Here command exists and the key will not be duplicate

    // Erase the pair with old key
    m_commands.erase(itr_keys->second);
    m_commands.emplace(new_key, to_change);

    itr_keys->second = new_key;

    return true;
}


char CCommandKeys::get_key(const string & command) const {
    string to_change = command;
    transform(to_change.begin(), to_change.end(), to_change.begin(), ::toupper);

    auto itr = m_keys.find(to_change);
    if (itr == m_keys.end()) {
        return '\0';
    }

    return itr->second;
}


std::string CCommandKeys::get_command(char key) const {
    key = ::tolower(key);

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
    string to_find = command;
    transform(to_find.begin(), to_find.end(), to_find.begin(), ::toupper);

    auto itr = m_command_availability.find(to_find);

    if (itr == m_command_availability.end()) {
        return false;
    }

    return game_is_on ? itr->second.second : itr->second.first;
}
