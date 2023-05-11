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

    m_objects.clear();

    m_objects.emplace('-', "BULLET");
    m_objects.emplace('9', "CHERRY");
    m_objects.emplace('.', "COIN");
    m_objects.emplace(' ', "EMPTY_FIELD");
    m_objects.emplace('@', "GHOST");
    m_objects.emplace('G', "GUN");
    m_objects.emplace('<', "PACMAN");
    m_objects.emplace('#', "WALL");
}


void CObjectsAppearance::change_appearance(const std::string & object, char new_value) {
    auto itr = m_appearances.find(object);
    if (itr == m_appearances.end()) {
        throw invalid_argument("Object not found.");
    }

    // Here it has to be inside
    m_objects.erase(itr->second);
    if (m_objects.emplace(new_value, object).second == false) {
        throw invalid_argument("Two objects cannot have the same appearance.");
    }

    itr->second = new_value;
}


char CObjectsAppearance::get_appearance(const std::string & object) const {
    auto itr = m_appearances.find(object);
    if (itr == m_appearances.end()) {
        throw invalid_argument("Objects appearance not found.");
    }

    return itr->second;
}


const std::string & CObjectsAppearance::get_object(const char appearance) const {
    auto itr = m_objects.find(appearance);
    if (itr == m_objects.end()) {
        throw invalid_argument("Object not found.");
    }

    return itr->second;
}
