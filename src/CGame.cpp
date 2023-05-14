/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <set>
#include "CGame.h"

using namespace std;

void CGame::set_map(const CMap & new_map) {
    m_map = std::make_unique<CMap>(new_map);
}


const CMap & CGame::get_map() const {
    return *m_map;
}


void CGame::add_moving_object(shared_ptr<CDynamicObject> object) {
    m_moving_objects.emplace_back(object);
}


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
            continue;
        }

        m_map->get_field(itr->get_position()).del_dynamic_object();
    }

    m_moving_objects = new_vector;
}


void CGame::pick_items() {
    set<CPosition> used_teleports;

    for (auto & character : m_moving_objects) {
        CPosition old_position = character->get_position();

        // So the object is standing on a teleport, and since it is in this set (see code down below), this teleport was
        // already used, so it shouldn't be used again
        if (used_teleports.find(old_position) != used_teleports.end()) {
            continue;
        }

        // There is no teleport or the teleport was not used yet
        character->pick_item();

        // There was no item or the item was not a teleport (position did not change) and the item was already picked up
        if (character->get_position() == old_position) {
            continue;
        }

        // If there was no-one on the other side of the teleport, just delete this object from old field and add it on
        // the new field (teleported)
        if (!m_map->get_field(character->get_position()).is_occupied(true)) {
            m_map->get_field(old_position).del_dynamic_object();
            m_map->get_field(character->get_position()).add_dynamic_object(character->clone());

            // This shouldn't be really necessary, since no-one is on the other side
            used_teleports.emplace(character->get_position());
            used_teleports.emplace(old_position);

            continue;
        }

        // Get the object on the other side of the teleport. Other side of the teleport it at current position of the
        // character, since it has already teleported
        shared_ptr<CDynamicObject> second_object = m_map->get_field(character->get_position())
                .get_dynamic_object();

        // We set the position back, so we can use swap_positions() method
        // Only one parameter expected, the change will happen in swap_positions()
        character->set_position(old_position);
        swap_positions(*character, *second_object);

        // Adds record about using the teleport, so the second object, which didn't pick up item yet, wouldn't use it
        // for second time
        used_teleports.emplace(character->get_position());
        used_teleports.emplace(old_position);
    }
}


void CGame::update_positions() {
    for (auto & character : m_moving_objects) {
        CPosition possible_position = character->get_next_position(m_map, m_pacman->get_position());

        if (m_map->position_is_valid(possible_position)) {
            // Here I know that the position is valid
            if (m_map->get_field(possible_position).is_occupied(true)) {
                collision(*character, *m_map->get_field(possible_position).get_dynamic_object());
                continue;
            }

            m_map->get_field(character->get_position()).del_dynamic_object();
            m_map->get_field(possible_position).add_dynamic_object(character);
            character->set_position(possible_position, m_map->get_field(possible_position));
            continue;
        }

        // Pass the information to the character, that he hit the wall
        character->hit_wall();
    }
}


void CGame::collision(CDynamicObject & first, CDynamicObject & second) const {
    if (first.get_attack_power() > second.get_attack_power()) {
        first.subtract_live();
    } else if (first.get_attack_power() < second.get_attack_power()) {
        second.subtract_live();
    } else {
        swap_positions(first, second);
    }
}


void CGame::swap_positions(CDynamicObject & first, CDynamicObject & second) const {
    const CPosition & first_position = first.get_position();
    const CPosition & second_position = second.get_position();

    try {
        first.set_position(second_position, m_map->get_field(second_position));
        second.set_position(first_position, m_map->get_field(first_position));

        m_map->get_field(first_position).add_dynamic_object(second.clone());
        m_map->get_field(second_position).add_dynamic_object(first.clone());
    } catch (const exception & e) {
        throw logic_error("Unexpected behaviour in CGame::swap_positions().");
    }
}
