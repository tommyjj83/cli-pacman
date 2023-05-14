/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CGhost.h"

CPosition CGhost::get_next_position(const CMap & map, const CPosition & pacman_position) {
    CPosition new_position = m_moving_mode->move(m_position, m_direction, pacman_position, map);

    // This just changes position according to new position
    if (new_position == m_position) {
        m_direction = EDirection::NONE;
    } else if (new_position == m_position + EDirection::LEFT) {
        m_direction = EDirection::LEFT;
    } else if (new_position == m_position + EDirection::UP) {
        m_direction = EDirection::UP;
    } else if (new_position == m_position + EDirection::RIGHT) {
        m_direction = EDirection::RIGHT;
    } else if (new_position == m_position + EDirection::DOWN) {
        m_direction = EDirection::DOWN;
    }

    return new_position;
}


bool CGhost::pick_item() {
    if (auto field = m_field.lock()) {
        return field->pick_item(false);
    } else {
        return false;
    }
}


void CGhost::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    os << appearance.get_appearance("GHOST");
}


void CGhost::hit_wall() {
    // Does nothing, this is handled by move functions
}


void CGhost::set_attack_power(size_t new_power) {
    m_attack_power = new_power;
}

void CGhost::set_moving_mode(const CMove & moving_mode) {
    m_moving_mode = moving_mode.clone();
}