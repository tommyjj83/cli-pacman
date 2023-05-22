/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
#include "CField.h"

using namespace std;

bool CField::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    if (m_has_someone_on) {     // Moving object has the highest priority, but it's not printed here
        return false;
    } else if (m_static_object) {   // Secondly the static object
        m_static_object->print(os, appearance);
    } else if (!m_is_accessible) {  // It's wall
        os << appearance.get_appearance("WALL");
    } else {    // Empty field
        os << appearance.get_appearance("EMPTY_FIELD");
    }

    return true;
}


bool CField::pick_item(CPacMan & pacman) {
    if (!m_static_object) {
        return false;
    }

    CPosition old_position = pacman.get_position();
    if (m_static_object->pick(pacman) == false) {
        return false;
    }

    // If it's not a teleport, the item should be deleted after pickup
    if (old_position == pacman.get_position()) {
        m_static_object.reset();
    }

    return true;
}


bool CField::is_accessible() const {
    return m_is_accessible;
}


bool CField::is_occupied(bool dynamic) const {
    if (dynamic) {
        return m_has_someone_on;
    } else {
        return m_static_object ? true : false;
    }
}


void CField::add_static_object(const CStaticObject & object) {
    m_static_object = object.clone();
}


void CField::update_static_object() {
    if (m_static_object == nullptr) {
        return;
    }

    --(*m_static_object);
    if (!(*m_static_object)) {  // Uses bool operator of CStaticObject class
        m_static_object.reset();
    }
}


void CField::set_accessibility(bool accessible) {
    m_is_accessible = accessible;
}
