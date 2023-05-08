/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include <stdexcept>
#include "CObjectsAppearance.h"

using namespace std;

void CObjectsAppearance::initialize_default() {
    m_appearances.clear();

    m_appearances.emplace("BULLET", '-');
    m_appearances.emplace("CHERRY", '9');
    m_appearances.emplace("COIN", '.');
    m_appearances.emplace("EMPTY_FIELD", ' ');
    m_appearances.emplace("GHOST", '@');
    m_appearances.emplace("GUN", 'G');
    m_appearances.emplace("PACMAN", '<');
    m_appearances.emplace("WALL", '#');
}


bool CObjectsAppearance::change_appearance(const std::string & object, char new_value) {
    auto itr = m_appearances.find(object);
    if (itr == m_appearances.end()) {
        return false;
    }

    itr->second = new_value;

    return true;
}


char CObjectsAppearance::get_appearance(const std::string & object) const {
    auto itr = m_appearances.find(object);
    if (itr == m_appearances.end()) {
        throw invalid_argument("Objects appearance not found.");
    }

    return itr->second;
}

