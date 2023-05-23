/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include <stdexcept>
#include <algorithm>
#include "CObjectsAppearance.h"

using namespace std;

void CObjectsAppearance::initialize_default() {
    m_appearances.clear();

    m_appearances.emplace("CHERRY", '9');
    m_appearances.emplace("COIN", '.');
    m_appearances.emplace("EMPTY_FIELD", ' ');
    m_appearances.emplace("GHOST", '@');
    m_appearances.emplace("PACMAN", '<');
    m_appearances.emplace("VULNERABLE_GHOST", '&');
    m_appearances.emplace("WALL", '#');
    m_appearances.emplace("GUN", '!');
    m_appearances.emplace("TELEPORT", 'O');

    m_objects.clear();

    m_objects.emplace('9', "CHERRY");
    m_objects.emplace('.', "COIN");
    m_objects.emplace(' ', "EMPTY_FIELD");
    m_objects.emplace('@', "GHOST");
    m_objects.emplace('<', "PACMAN");
    m_objects.emplace('&', "VULNERABLE_GHOST");
    m_objects.emplace('#', "WALL");
    m_objects.emplace('!', "GUN");
    m_objects.emplace('O', "TELEPORT");
}


void CObjectsAppearance::change_appearance(const string & object, char new_value) {
    string object_to_change = object;
    transform(object_to_change.begin(), object_to_change.end(), object_to_change.begin(), ::toupper);

    // Does the object even exist?
    auto itr_appearance = m_appearances.find(object_to_change);
    if (itr_appearance == m_appearances.end()) {
        throw invalid_argument("Object not found.");
    }

    // Wouldn't there be a second object with the same appearance
    auto itr_object = m_objects.find(new_value);
    if (itr_object != m_objects.end()) {
        throw invalid_argument("Two objects cannot have the same appearance.");
    }

    // Here the object exists and its appearance will be unique

    // Erase the pair with old appearance and add a new one
    m_objects.erase(itr_appearance->second);
    m_objects.emplace(new_value, object_to_change);

    itr_appearance->second = new_value;
}


char CObjectsAppearance::get_appearance(const string & object) const {
    string to_change = object;
    transform(to_change.begin(), to_change.end(), to_change.begin(), ::toupper);

    auto itr = m_appearances.find(to_change);
    if (itr == m_appearances.end()) {
        return '\0';
    }

    return itr->second;
}


string CObjectsAppearance::get_object(const char appearance) const {
    auto itr = m_objects.find(appearance);
    if (itr == m_objects.end()) {
        return "";
    }

    return itr->second;
}


map<string, char>::const_iterator CObjectsAppearance::begin() const {
    return m_appearances.begin();
}


map<string, char>::const_iterator CObjectsAppearance::end() const {
    return m_appearances.end();
}
