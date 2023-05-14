/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CBullet.h"

bool CBullet::pick_item() {
    if (auto field = m_field.lock()) {
        return field->pick_item(false);
    } else {
        return false;
    }
}


CPosition CBullet::get_next_position(const CMap & map, const CPosition & pacman_position) {
    return m_position + m_direction;
}


void CBullet::hit_wall() {
    m_lives = 0;
}


void CBullet::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    os << appearance.get_appearance("BULLET");
}


void CBullet::set_attack_power(size_t new_power) {
    m_attack_power = new_power;
}
