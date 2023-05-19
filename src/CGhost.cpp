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
    return false;   // Ghost does not pick items
}


void CGhost::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    if (m_is_vulnerable) {
        os << appearance.get_appearance("VULNERABLE_GHOST");
    } else {
        os << appearance.get_appearance("GHOST");
    }
}


void CGhost::hit_wall() {
    // Does nothing, this is handled by move functions
}


void CGhost::set_attack_power(size_t new_power) {
    m_attack_power = new_power;
}


void CGhost::activate_moving_mode(const EMovingMode & moving_mode, double speed) {
    m_moving_mode = m_moving_modes.find(moving_mode)->second->clone();
    m_speed = speed;

    switch (moving_mode) {
        case EMovingMode::NORMAL:
            m_attack_power = 2;     // Normally
            break;

        case EMovingMode::NONE:     // Should not happen
            break;

        case EMovingMode::RUN_AWAY:
            m_attack_power = 1;     // Most vulnerable
            m_is_vulnerable = true;
            break;
    }
}