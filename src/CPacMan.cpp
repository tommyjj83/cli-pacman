/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <memory>
#include "CPacMan.h"

using namespace std;

CPosition CPacMan::get_next_position(const CMap & map, const CPosition & pacman_position) {
    return m_position + m_direction;
}


bool CPacMan::pick_item() {
    if (auto field = m_field.lock()) {
        return field->pick_item(true);
    }

    return false;
}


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


CPacMan & CPacMan::add_usable_item(const std::string & name) {
    m_items.emplace(name);
}


bool CPacMan::shoot() {
    // TODO shooting
}


void CPacMan::set_score(size_t new_score) {
    m_score = new_score;
}


size_t CPacMan::get_score() const {
    return m_score;
}
