/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <set>
#include <stdexcept>
#include "CGame.h"

using namespace std;

void CGame::print(const CInterface & interface) const {
    // This part of the code prints out the map
    CPosition map_size = m_map.get_map_size();

    for (size_t row = 0; row < map_size.m_x; row++) {
        for (size_t column = 0; column < map_size.m_y; column++) {
            if (m_map.get_field(CPosition{row, column})->print(interface.m_os, interface.m_appearance) == true) {
                continue;
            }

            if (CPosition{row, column} == m_pacman->get_position()) {
                CPacMan::print(interface.m_os, interface.m_appearance);
                continue;
            }   // else it is a ghost

            m_ghosts[0]->print(interface.m_os, interface.m_appearance);
        }

        interface.m_os << '\n';
    }
}


void CGame::set_map(const CMap & new_map) {
    m_map = new_map;
}


const CMap & CGame::get_map() const {
    return m_map;
}


void CGame::add_ghost(const shared_ptr<CGhost> & ghost) {
    m_ghosts.emplace_back(ghost);
}


void CGame::update() {
    static size_t hunting_time = 0;

    // Main logic
    update_positions();
    pick_items();
    delete_inactive();

    // Which can happen only when pacman is hunting
    if (m_pacman->is_hunting) {
        hunting_time++;
    }

    // End hunting if it has already been for m_settings.hunting_time rounds
    if (hunting_time >= m_settings.hunting_time) {
        end_hunting();
        hunting_time = 0;
    }
}


void CGame::delete_inactive() {
    // Here it's assumed, that only one ghost can be killed in one move
    for (auto ghost = m_ghosts.begin(); ghost != m_ghosts.end(); ghost++) {
        if ((*ghost)->is_alive()) {
            continue;
        }

        m_ghosts.erase(ghost);
        m_map.get_field((*ghost)->get_position())->m_has_someone_on = false;
    }
}


void CGame::pick_items() {
    CPosition old_position = m_pacman->get_position();
    m_pacman->pick_item();

    // The item was not teleport, so it already did its work
    if (m_pacman->get_position() == old_position && !m_pacman->is_hunting) {
        return;
    }

    // It's hunting time
    // Here it doesn't matter, if start_hunting() will be called more times. It has no effect if it is already set
    if (m_pacman->is_hunting) {
        start_hunting();
    }

    // So teleport was not picked up
    if (m_pacman->get_position() == old_position) {
        return;
    }

    // Teleport was picked up

    // If there was no-one on the other side of the teleport, just delete this object from old field and add it on
    // the new field (teleported)
    if (!m_map.get_field(m_pacman->get_position())->is_occupied(true)) {
        m_pacman->set_position(m_pacman->get_position(), m_map.get_field(m_pacman->get_position()));
        m_map.get_field(old_position)->m_has_someone_on = false;
        m_map.get_field(m_pacman->get_position())->m_has_someone_on = true;

        return;
    }

    m_pacman->set_position(m_pacman->get_position(), m_map.get_field(m_pacman->get_position()));
    m_map.get_field(old_position)->m_has_someone_on = false;
    m_map.get_field(m_pacman->get_position())->m_has_someone_on = true;

    // Handle collision of pacman with a ghost
    pacman_collision();
}


void CGame::update_positions() {
    // New position of Pacman
    int number_or_moves = static_cast<int>(m_pacman->get_speed());
    if (rand() % 100 < (m_pacman->get_speed() - number_or_moves) * 100) {  // Counts decimal places
        number_or_moves++;
    }

    for (int i = 0; i < number_or_moves; i++) {
        // Possible next position of the object
        CPosition possible_position = m_pacman->get_next_position();
        CPosition old_position = m_pacman->get_position();

        // Since the position is not valid, do nothing, carry on
        if (!m_map.position_is_valid(possible_position) || possible_position == old_position) {
            continue;
        }

        // Here I know that the position is valid and different

        // Check for collisions
        if (m_map.get_field(possible_position)->is_occupied(true)) {
            // Preparation for the function, which needs pacman to be on the same position with the ghost
            m_pacman->set_position(possible_position, m_map.get_field(possible_position));
            m_map.get_field(old_position)->m_has_someone_on = false;
            m_map.get_field(possible_position)->m_has_someone_on = true;

            pacman_collision();     // Handles everything about collisions
            break;
        }

        m_pacman->set_position(possible_position, m_map.get_field(possible_position));
        m_map.get_field(old_position)->m_has_someone_on = false;
        m_map.get_field(possible_position)->m_has_someone_on = true;

        m_pacman->pick_item();
    }

    // This position does not change, and if pacman is caught, the round ends anyway
    CPosition pacman_position = m_pacman->get_position();
    for (const auto & ghost: m_ghosts) {
        // Determines, how many times should the object move
        number_or_moves = static_cast<int>(ghost->get_speed());
        if (rand() % 100 < (ghost->get_speed() - number_or_moves) * 100) {  // Counts decimal places
            number_or_moves++;
        }

        for (int i = 0; i < number_or_moves; i++) {
            // Possible next position of the object
            CPosition possible_position = ghost->get_next_position(m_map, pacman_position);
            CPosition old_position = ghost->get_position();

            if (!m_map.position_is_valid(possible_position) || possible_position == old_position) {
                // It just stays on the same spot
                return;
            }

            // Here I know that the position is valid

            // If the field isn't occupied, just change the position
            if (!m_map.get_field(possible_position)->is_occupied(true)) {
                ghost->set_position(possible_position, m_map.get_field(possible_position));
                m_map.get_field(old_position)->m_has_someone_on = false;
                m_map.get_field(possible_position)->m_has_someone_on = true;

                return;
            }

            // The collision is with pacman
            if (pacman_position == possible_position) {
                ghost->set_position(possible_position, m_map.get_field(possible_position));
                m_map.get_field(old_position)->m_has_someone_on = false;
                m_map.get_field(possible_position)->m_has_someone_on = true;
                pacman_collision();
            } else {    // The collision is with another ghost
                swap_positions(ghost, get_ghost_with_position(possible_position));
            }
        }
    }
}


void CGame::swap_positions(const shared_ptr<CGhost> & first, const shared_ptr<CGhost> & second) const {
    const CPosition & first_position = first->get_position();
    const CPosition & second_position = second->get_position();

    // Here, since it just swaps positions, the positions should be valid
    first->set_position(second_position, m_map.get_field(second_position));
    second->set_position(first_position, m_map.get_field(first_position));
}


void CGame::start_hunting() const {
    m_pacman->set_speed(m_settings.hunting_pacman_speed);
    m_pacman->is_hunting = true;

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->set_speed(m_settings.vulnerable_ghost_speed);
        ghost->activate_moving_mode(EMovingMode::RUN_AWAY, m_settings.vulnerable_ghost_speed);
        ghost->m_is_being_hunted = true;
    }
}


void CGame::end_hunting() const {
    m_pacman->set_speed(m_settings.pacman_speed);
    m_pacman->is_hunting = false;

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->set_speed(m_settings.ghost_speed);
        ghost->activate_moving_mode(EMovingMode::NORMAL, m_settings.vulnerable_ghost_speed);
        ghost->m_is_being_hunted = false;
    }
}


std::shared_ptr<CGhost> CGame::get_ghost_with_position(const CPosition & position) const {
    for (auto & ghost : m_ghosts) {
        if (ghost->get_position() == position) {
            return ghost;
        }
    }

    return nullptr;
}


void CGame::pacman_collision() const {
    if (m_pacman->is_hunting) {
        get_ghost_with_position(m_pacman->get_position())->kill();
        m_pacman->set_position(m_pacman->get_position(), m_map.get_field(m_pacman->get_position()));
    } else {
        m_pacman->subtract_live();

        CPosition new_position = m_map.get_random_valid_position();
        m_pacman->set_position(new_position, m_map.get_field(new_position));
        m_map.get_field(new_position)->m_has_someone_on = true;
    }
}
