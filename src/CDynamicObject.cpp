/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CDynamicObject.h"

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


void CDynamicObject::set_position(const CPosition & new_position, std::weak_ptr<CField> new_field) {
    m_position = new_position;
    m_field = std::move(new_field);
}


const CPosition & CDynamicObject::get_position() const {
    return m_position;
}


size_t CDynamicObject::get_attack_power() const {
    return m_attack_power;
}
