/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CGhost.h"
#include <cstdlib>

CPosition CGhost::get_next_position() {
    // Direction is changed, when wall is hit
    return m_position + m_direction;
}


bool CGhost::pick_item() {
    return true; // Ghost does not pick up items
}


void CGhost::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    os << appearance.get_appearance(EObjects::GHOST);
}


void CGhost::hit_wall() {
    m_direction = EDirection(rand() % 5);
}


void CGhost::set_attack_power(size_t new_power = 2) {
    m_attack_power = new_power;
}
