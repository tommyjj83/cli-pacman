/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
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


void CGhost::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    if (m_is_being_hunted) {
        os << appearance.get_appearance("VULNERABLE_GHOST");
    } else {
        os << appearance.get_appearance("GHOST");
    }
}


void CGhost::activate_moving_mode(const EMovingMode & moving_mode, double speed) {
    m_moving_mode = m_moving_modes.find(moving_mode)->second->clone();
    m_speed = speed;

    switch (moving_mode) {
        case EMovingMode::NORMAL:   // Normally
            m_is_being_hunted = false;
            break;

        case EMovingMode::NONE:     // Should not happen
            break;

        case EMovingMode::RUN_AWAY: // Most vulnerable
            m_is_being_hunted = true;
            break;
    }
}


void CGhost::set_speed(double new_speed) {
    m_speed = new_speed;
}


double CGhost::get_speed() const {
    return m_speed;
}


void CGhost::set_position(const CPosition & new_position, const std::weak_ptr<CField> & new_field) {
    m_position = new_position;
    m_field = new_field;
}


const CPosition & CGhost::get_position() const {
    return m_position;
}


void CGhost::kill() {
    m_lives = 0;
}

bool CGhost::is_alive() const {
    return m_lives > 0;
}
