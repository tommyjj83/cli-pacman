/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CPacMan.h"

CPosition CPacMan::get_next_position(const CMap & map, const CPosition & pacman_position) {
    return m_position + m_direction;
}


bool CPacMan::pick_item() {}


void CPacMan::hit_wall() {
    // Do nothing
}


void CPacMan::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    os << appearance.get_appearance("PACMAN");
}


void CPacMan::set_attack_power(size_t new_power) {
    m_attack_power = new_power;
}


void CPacMan::change_direction(const EDirection & new_direction) {
    m_direction = new_direction;
}


bool CPacMan::shoot() {
    // TODO shooting
}
