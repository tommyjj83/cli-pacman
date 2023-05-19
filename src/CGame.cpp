/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <set>
#include <limits>
#include "CGame.h"

using namespace std;

void CGame::set_map(const CMap & new_map) {
    m_map = new_map;
}


const CMap & CGame::get_map() const {
    return m_map;
}


void CGame::add_ghost(const shared_ptr<CDynamicObject> & ghost) {
    m_ghosts.emplace_back(ghost);
}


void CGame::update() {
    static size_t hunting_time = 0;

    // Main logic
    update_positions();
    pick_items();
    delete_inactive();

    // Which can happen only when pacman is hunting
    if (m_pacman->get_speed() == m_settings.hunting_pacman_speed) {
        hunting_time++;
    }

    // End hunting if it has already been for m_settings.hunting_time rounds
    if (hunting_time >= m_settings.hunting_time) {
        end_hunting();
        hunting_time = 0;
    }
}


void CGame::delete_inactive() {
    vector<shared_ptr<CDynamicObject>> new_vector;

    for (auto & itr : m_ghosts) {
        if (itr->is_alive()) {
            new_vector.emplace_back(itr);
            continue;
        }

        m_map.get_field(itr->get_position()).del_dynamic_object();
    }

    m_ghosts = new_vector;
}


void CGame::pick_items() {
    CPosition old_position = m_pacman->get_position();
    m_pacman->pick_item();

    // The item was not teleport, so it already did its work
    if (m_pacman->get_position() == old_position && m_pacman->get_attack_power() != numeric_limits<size_t>::max()) {
        return;
    }

    // It's hunting time
    if (m_pacman->get_attack_power() == numeric_limits<size_t>::max()) {
        start_hunting();
        return;
    }

    // Teleport was picked up

    // If there was no-one on the other side of the teleport, just delete this object from old field and add it on
    // the new field (teleported)
    if (!m_map.get_field(m_pacman->get_position()).is_occupied(true)) {
        m_map.get_field(old_position).del_dynamic_object();
        m_map.get_field(m_pacman->get_position()).add_dynamic_object(m_pacman->clone());

        return;
    }

    // Handle collision
    collision(m_pacman, m_map.get_field(m_pacman->get_position()).get_dynamic_object());
    m_map.set_random_valid_position(m_pacman);     // Sets random position for pacman
}


void CGame::update_positions() {
    // Next positions of ghosts
    for (const auto & character: m_ghosts) {
        // Determines, how many times should the object move
        int number_or_moves = static_cast<int>(character->get_speed());
        if (rand() % 100 < (character->get_speed() - number_or_moves) * 100) {  // Counts decimal places
            number_or_moves++;
        }

        for (int i = 0; i < number_or_moves; i++) {
            move_one_field(character);
        }

        // New position of Pacman
        number_or_moves = static_cast<int>(m_pacman->get_speed());
        if (rand() % 100 < (m_pacman->get_speed() - number_or_moves) * 100) {  // Counts decimal places
            number_or_moves++;
        }

        for (int i = 0; i < number_or_moves; i++) {
            move_one_field(m_pacman);
            m_pacman->pick_item();
        }

    }
}


void CGame::collision(shared_ptr<CDynamicObject> & first, shared_ptr<CDynamicObject> second) const {
    if (first->get_attack_power() > second->get_attack_power()) {
        first->subtract_live();
        m_map.set_random_valid_position(second);
    } else if (first->get_attack_power() < second->get_attack_power()) {
        second->subtract_live();
        m_map.set_random_valid_position(first);
    } else {
        swap_positions(first, second);
    }
}


void CGame::swap_positions(const shared_ptr<CDynamicObject> & first, const shared_ptr<CDynamicObject> & second) const {
    const CPosition & first_position = first->get_position();
    const CPosition & second_position = second->get_position();

    try {
        first->set_position(second_position, m_map.get_field(second_position));
        second->set_position(first_position, m_map.get_field(first_position));

        m_map.get_field(first_position).add_dynamic_object(second);
        m_map.get_field(second_position).add_dynamic_object(first);
    } catch (const exception & e) {
        // Get field should always work
        throw logic_error("Unexpected behaviour in CGame::swap_positions().");
    }
}


void CGame::move_one_field(shared_ptr<CDynamicObject> & object) const {
    // Possible next position of the object
    CPosition possible_position = object->get_next_position(m_map, object->get_position());

    if (!m_map.position_is_valid(possible_position)) {
        // Pass the information to the object, that he hit the wall
        // Here I assume, since all objects move one field ad the time, that it really hit the wall, not leaved
        // the map
        object->hit_wall();

        return;
    }

    // Here I know that the position is valid

    // Check for collisions
    if (m_map.get_field(possible_position).is_occupied(true)) {
        collision(object, m_map.get_field(possible_position).get_dynamic_object());
        return;
    }

    // Finally change position
    m_map.get_field(object->get_position()).del_dynamic_object();
    m_map.get_field(possible_position).add_dynamic_object(object);
    object->set_position(possible_position, m_map.get_field(possible_position));
}


void CGame::start_hunting() {
    m_pacman->set_speed(m_settings.hunting_pacman_speed);
    // This assumes that all ghosts have the same attack power (which they should)
    m_pacman->set_attack_power(m_ghosts[0]->get_attack_power() + 1);

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->set_speed(m_settings.vulnerable_ghost_speed);
        ghost->activate_moving_mode(EMovingMode::RUN_AWAY, m_settings.vulnerable_ghost_speed);
    }
}

void CGame::end_hunting() {
    m_pacman->set_speed(m_settings.pacman_speed);
    // This assumes that all ghosts have the same attack power (which they should)
    m_pacman->set_attack_power(1);

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->set_speed(m_settings.ghost_speed);
        ghost->activate_moving_mode(EMovingMode::NORMAL, m_settings.vulnerable_ghost_speed);
    }
}