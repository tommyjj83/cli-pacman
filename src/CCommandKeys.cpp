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
    m_keys.emplace("SHOOT", 'g');
    m_keys.emplace("NEW_GAME", 'n');
    m_keys.emplace("HELP", 'h');
}


bool CCommandKeys::change_key(const std::string & command, char new_key) {
    auto itr = m_keys.find(command);
    if (itr == m_keys.end()) {
        return false;
    }

    itr->second = new_key;

    return true;
}


char CCommandKeys::get_key(const std::string & command) const {
    auto itr = m_keys.find(command);
    if (itr == m_keys.end()) {
        throw invalid_argument("Commands key not found.");
    }

    return itr->second;
}
