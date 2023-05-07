/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CBullet.h"

bool CBullet::pick_item() {}


CPosition CBullet::get_next_position() {}


void CBullet::hit_wall() {
    m_lives = 0;
}

void CBullet::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    os << appearance.get_appearance(EObjects::BULLET);
}

void CBullet::set_attack_power(size_t new_power = 3) {
    m_attack_power = new_power;
}