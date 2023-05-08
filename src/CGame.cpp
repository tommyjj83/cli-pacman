/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CGame.h"

using namespace std;

void CGame::update() {
    update_positions();
    pick_items();
    delete_inactive();
}


void CGame::delete_inactive() {
    vector<shared_ptr<CDynamicObject>> new_vector;

    for (auto & itr : m_moving_objects) {
        if (itr->is_alive()) {
            new_vector.emplace_back(itr);
        }
    }

    m_moving_objects = new_vector;
}


void CGame::pick_items() {
    for (auto & character : m_moving_objects) {
        character->pick_item();
    }
}


void CGame::update_positions() {
    for (auto & character : m_moving_objects) {
        CPosition possible_position = character->get_next_position();

        if (m_map.position_is_valid(possible_position)) {
            // Here I know that the position is valid
            if (m_map.get_field(possible_position).is_occupied(true)) {
                collision(*character, m_map.get_field(possible_position).get_dynamic_object());
                continue;
            }

            m_map.get_field(character->get_position()).del_dynamic_object();
            m_map.get_field(possible_position).add_dynamic_object(*character);
            character->set_position(possible_position, m_map.get_field(possible_position));
            continue;
        }

        // Pass the information to the character, that he hit the wall
        character->hit_wall();
    }
}


void CGame::collision(CDynamicObject & first, CDynamicObject & second) {
    if (first.get_attack_power() > second.get_attack_power()) {
        first.subtract_live();
    } else if (first.get_attack_power() < second.get_attack_power()) {
        second.subtract_live();
    } else {
        swap_positions(first, second);
    }
}


void CGame::swap_positions(CDynamicObject & first, CDynamicObject & second) {
    const CPosition & tmp = first.get_position();
    first.set_position(second.get_position());
    second.set_position(tmp);
}
