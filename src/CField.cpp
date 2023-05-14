/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CField.h"

using namespace std;

void CField::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    if (auto locked = m_moving_object.lock()) {     // Moving object has the highest priority
        locked->print(os, appearance);
    } else if (m_static_object) {   // Secondly the static object
        m_static_object->print(os, appearance);
    } else if (!m_is_accessible) {  // It's wall
        os << appearance.get_appearance("WALL");
    } else {    // Empty field
        os << appearance.get_appearance("EMPTY_FIELD");
    }
}


bool CField::pick_item(bool can_pick_items) {
    if (!m_static_object) {
        return false;
    }

    if (auto object = m_moving_object.lock()) {
        CPosition old_position = object->get_position();
        if (m_static_object->pick(*object, can_pick_items) == false) {
            return false;
        }

        // If it's not a teleport, the item should be deleted after pickup
        if (old_position == object->get_position()) {
            m_static_object.reset();
        }

        return true;
    } else {    // No moving object on the field
        return false;
    }
}


bool CField::is_accessible() const {
    return m_is_accessible;
}


bool CField::is_occupied(bool dynamic) const {
    if (dynamic) {
        return m_moving_object.lock() ? true : false;
    } else {
        return m_static_object ? true : false;
    }
}


void CField::add_dynamic_object(std::weak_ptr<CDynamicObject> object) {
    m_moving_object = std::move(object);
}


void CField::del_dynamic_object() {
    m_moving_object.reset();
}


shared_ptr<CDynamicObject> CField::get_dynamic_object() {
    if (auto locked = m_moving_object.lock()) {
        return locked;
    }

    return nullptr;
}


void CField::add_static_object(const CStaticObject & object) {
    m_static_object = object.clone();
}


void CField::set_accessibility(bool accessible) {
    m_is_accessible = accessible;
}
