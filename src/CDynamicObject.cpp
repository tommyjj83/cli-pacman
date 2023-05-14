/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CDynamicObject.h"

using namespace std;

void CDynamicObject::add_live() {
    m_lives++;
}


bool CDynamicObject::subtract_live() {
    m_lives--;
    return m_lives != 0;
}


bool CDynamicObject::is_alive() const {
    return m_lives != 0;
}


void CDynamicObject::set_position(const CPosition & new_position, weak_ptr<CField> new_field) {
    m_position = new_position;

    if (new_field.expired()) {
        return;
    }

    m_field = std::move(new_field);
}


const CPosition & CDynamicObject::get_position() const {
    return m_position;
}


size_t CDynamicObject::get_attack_power() const {
    return m_attack_power;
}
