/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
#include <memory>
#include "CPacMan.h"
#include "CField.h"

using namespace std;

CPosition CPacMan::get_next_position() const {
    return m_position + m_direction;
}


bool CPacMan::pick_item(CField & field) {
    return field.pick_item(*this);
}


void CPacMan::print(ostream & os, const CObjectsAppearance & appearance) {
    if (!os) {
        return;
    }

    os << appearance.get_appearance("PACMAN");
}


void CPacMan::change_direction(const EDirection & new_direction) {
    m_direction = new_direction;
}


void CPacMan::set_score(size_t new_score) {
    m_score = new_score;
}


size_t CPacMan::get_score() const {
    return m_score;
}


void CPacMan::set_speed(int new_speed) {
    m_speed = new_speed;
}


int CPacMan::get_speed() const {
    return m_speed;
}


void CPacMan::set_position(const CPosition & new_position) {
    m_position = new_position;
}


const CPosition & CPacMan::get_position() const {
    return m_position;
}


bool CPacMan::subtract_live() {
    m_lives -= m_lives == 0 ? 0 : 1;

    return m_lives > 0;
}


void CPacMan::add_live() {
    m_lives++;
}


bool CPacMan::is_alive() const {
    return m_lives > 0;
}
