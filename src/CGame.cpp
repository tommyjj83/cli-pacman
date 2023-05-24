/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <set>
#include <stdexcept>
#include <limits>
#include "CGame.h"
#include "CCoin.h"
#include "CCherry.h"
#include "CGun.h"
#include "CTeleport.h"

// Number of types of static items, not number of them currently being on the map
#define NUMBER_OF_STATIC_ITEMS 4

using namespace std;

void CGame::print(const CInterface & interface) const {
    // This part of the code prints out the map
    CPosition map_size = m_map.get_map_size();

    for (size_t row = 0; row < map_size.m_x; row++) {
        for (size_t column = 0; column < map_size.m_y; column++) {
            if (m_map.get_field(CPosition{row, column})->print(interface.m_os, interface.m_appearance) == true) {
                continue;
            }

            // False was returned, so some moving object is there

            if (CPosition{row, column} == m_pacman->get_position()) {
                CPacMan::print(interface.m_os, interface.m_appearance);
                continue;
            }   // else it is a ghost

            if (m_ghosts.empty()) {
                throw logic_error("Error while printing map. No ghost found.");
            }

            // All ghosts are the same
            m_ghosts[0]->print(interface.m_os, interface.m_appearance);
        }

        interface.m_os << '\n';
    }
}


void CGame::set_map(const CMap & new_map) {
    m_map = new_map;
}


void CGame::add_ghost(const shared_ptr<CGhost> & ghost) {
    m_ghosts.emplace_back(ghost);
}


void CGame::update() {
    static int hunting_time = 0;
    size_t pacman_score = m_pacman->get_score();

    // Main logic
    update_positions();
    m_map.update_static_items();
    add_static_item();

    // Counts number of coins on the map. Coin adds score, so this way its checked
    // Needed actions, like shutting the game down, are taken in CApplication
    for (size_t i = 0; i < m_pacman->get_score() - pacman_score; i++) {
        m_number_of_coins--;
    }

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
        // Ghost is killed, but the field, where he was is still occupied by pacman, so m_has_someone_on is not changed

        break;  // Only one ghost can be killed at one move
    }
}


void CGame::pick_items() {
    CPosition old_position = m_pacman->get_position();
    m_pacman->pick_item(*m_map.get_field(old_position));

    // The item was not teleport or a gun, so it already did its work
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
        m_pacman->set_position(m_pacman->get_position());
        m_map.get_field(old_position)->m_has_someone_on = false;
        m_map.get_field(m_pacman->get_position())->m_has_someone_on = true;

        return;
    }

    // There was someone on the other side

    m_map.get_field(old_position)->m_has_someone_on = false;
    m_map.get_field(m_pacman->get_position())->m_has_someone_on = true;

    // Handle collision of pacman with a ghost
    pacman_collision();
}


void CGame::update_positions() {
    // New position of Pacman
    change_pacman_position();

    // New ghosts positions
    change_ghosts_positions();
}


void CGame::change_pacman_position() {
    // First get how many fields will pacman move
    int number_of_moves = m_pacman->get_speed() / 100;
    if (rand() % 100 < m_pacman->get_speed() - number_of_moves * 100) {  // Counts decimal places
        number_of_moves++;
    }

    for (int i = 0; i < number_of_moves; i++) {
        CPosition old_position = m_pacman->get_position();
        CPosition possible_position = m_pacman->get_next_position();    // Possible next position of the object

        // Since the position is not valid, do nothing, carry on
        // This happens, when pacman hits the wall and his direction is not changed
        if (!m_map.position_is_valid(possible_position) || possible_position == old_position) {
            continue;
        }

        // Here I know that the position is valid and different (he should move)

        // Check for collisions
        if (m_map.get_field(possible_position)->is_occupied(true)) {
            // Preparation for the function, which needs pacman to be on the same position with the ghost
            m_pacman->set_position(possible_position);
            m_map.get_field(old_position)->m_has_someone_on = false;
            m_map.get_field(possible_position)->m_has_someone_on = true;

            pacman_collision();     // Handles everything about collisions
            pick_items();

            break;  // Breaks after there is collision with a ghost
        }

        m_pacman->set_position(possible_position);
        m_map.get_field(old_position)->m_has_someone_on = false;
        m_map.get_field(possible_position)->m_has_someone_on = true;

        pick_items();

        if (possible_position != m_pacman->get_position()) {    // If pacman stepped on a teleport, don't move anymore
            break;
        }
    }
}


void CGame::change_ghosts_positions() {
    for (const auto & ghost: m_ghosts) {
        CPosition pacman_position = m_pacman->get_position();   // Pacman can be killed and change position

        // Determines, how many times should the ghost move
        int number_of_moves = ghost->get_speed() / 100;
        if (rand() % 100 < ghost->get_speed() - number_of_moves * 100) {  // Counts decimal places
            number_of_moves++;
        }

        for (int i = 0; i < number_of_moves; i++) {
            // Possible next position of the object
            CPosition old_position = ghost->get_position();
            CPosition possible_position = ghost->get_next_position(m_map, pacman_position);

            if (!m_map.position_is_valid(possible_position) || possible_position == old_position) {
                // It just stays on the same spot
                break;
            }

            // Here I know that the position is valid

            // If the field isn't occupied, just change the position
            if (!m_map.get_field(possible_position)->is_occupied(true)) {
                ghost->set_position(possible_position);
                m_map.get_field(old_position)->m_has_someone_on = false;
                m_map.get_field(possible_position)->m_has_someone_on = true;

                continue;
            }

            // The collision is with pacman
            if (pacman_position == possible_position) {
                // Here I place both ghost and pacman on the same field. That is what pacman_collision() expects
                ghost->set_position(possible_position);
                m_map.get_field(old_position)->m_has_someone_on = false;
                m_map.get_field(possible_position)->m_has_someone_on = true;
                pacman_collision();

                return;     // When there is a collision, the movement part ends
            } else {    // The collision is with another ghost
                shared_ptr<CGhost> second = get_ghost_with_position(possible_position);
                if (second == nullptr) {
                    break;
                }

                swap_positions(ghost, get_ghost_with_position(possible_position));
            }
        }
    }
}


void CGame::swap_positions(const shared_ptr<CGhost> & first, const shared_ptr<CGhost> & second) {
    const CPosition first_position = first->get_position();
    const CPosition second_position = second->get_position();

    // Here, since it just swaps positions, the positions should be valid
    second->set_position(first_position);
    first->set_position(second_position);
}


void CGame::start_hunting() const {
    m_pacman->set_speed(m_settings.hunting_pacman_speed);
    m_pacman->is_hunting = true;

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->activate_moving_mode(EMovingMode::RUN_AWAY, m_settings.vulnerable_ghost_speed);
        ghost->m_is_being_hunted = true;
    }
}


void CGame::end_hunting() const {
    m_pacman->set_speed(m_settings.pacman_speed);
    m_pacman->is_hunting = false;

    for (const shared_ptr<CGhost> & ghost : m_ghosts) {
        ghost->activate_moving_mode(EMovingMode::NORMAL, m_settings.ghost_speed);
        ghost->m_is_being_hunted = false;
    }
}


shared_ptr<CGhost> CGame::get_ghost_with_position(const CPosition & position) const {
    for (auto & ghost : m_ghosts) {
        if (ghost->get_position() == position) {
            return ghost;
        }
    }

    cout << "Byl jsem tu" << endl;

    return nullptr;
}


void CGame::pacman_collision() {
    if (m_pacman->is_hunting) {
        get_ghost_with_position(m_pacman->get_position())->kill();
        delete_inactive();
    } else {
        m_pacman->subtract_live();

        // This should always return valid position, because at worst pacman just moved from one place which got free
        CPosition new_position = m_map.get_random_valid_position();
        m_pacman->set_position(new_position);
        m_map.get_field(new_position)->m_has_someone_on = true;
    }
}


void CGame::set_settings(const CGameSettings & new_settings) {
    m_settings = new_settings;
}


void CGame::create_game() {
    // Create map
    m_map = create_map(m_settings.map_width, m_settings.map_height);

    // Place pacman
    // Since there is always place for a pacman, this should never fail (see how create_map works)
    CPosition position = m_map.get_random_valid_position();
    m_pacman = make_shared<CPacMan>(CPacMan{3, m_settings.pacman_speed});
    m_pacman->set_position(position);
    m_map.get_field(position)->m_has_someone_on = true;

    // Place coins
    size_t number_of_coins = (m_settings.map_height * m_settings.map_width) / 100 + 2;
    for (size_t i = 0; i < number_of_coins; i++) {
        position = m_map.get_random_valid_position();

        // If I can't add another coin, just break from the loop
        if (position == CPosition{numeric_limits<size_t>::max(), numeric_limits<size_t>::max()}) {
            break;
        }

        // Stay as long as you can
        m_map.get_field(position)->add_static_object(CCoin{numeric_limits<int>::max()});
        increase_number_of_coins();
    }

    // Place ghosts
    m_ghosts.clear();
    size_t number_of_ghosts = (m_settings.map_height * m_settings.map_width) / 150;
    for (size_t num = 0; num < number_of_ghosts; num++) {
        position = m_map.get_random_valid_position();

        // If I can't add another ghost, just break from the loop
        if (position == CPosition{numeric_limits<size_t>::max(), numeric_limits<size_t>::max()}) {
            break;
        }

        m_ghosts.emplace_back(make_shared<CGhost>(CGhost{1, *CMove::choose_random_moving_mode(),
                                                         m_settings.ghost_speed}));
        (*(m_ghosts.end() - 1))->set_position(position);
        m_map.get_field(position)->m_has_someone_on = true;
    }
}


CMap CGame::create_map(size_t number_of_rows, size_t number_of_columns) {
    if (number_of_rows <= 5) {
        number_of_rows = 6;
    }

    if (number_of_columns <= 5) {
        number_of_columns = 6;
    }

    CMap map{number_of_rows, number_of_columns};  // All empty fields right now
    size_t number_of_walls = number_of_columns / 5;   // Number of walls in each row

    surround_map_by_walls(map);

    // For each row, select randomly number_of_walls walls, so none touch (and the map is fully accessible)
    for (size_t row = 1; row < number_of_rows - 1; row++) {
        size_t counter = 0;
        while (counter < number_of_walls) {
            size_t possible_wall = (rand() % (number_of_columns - 2)) + 1;

            if (!map.get_field(CPosition{row, possible_wall})->is_accessible()) {    // If it was already picked
                continue;
            }

            if (row == 1) {     // There is nothing to check, it's first row
                map.get_field(CPosition{row, possible_wall})->set_accessibility(false);
                counter++;
                continue;
            }

            if (touches_wall_above(map, CPosition{row, possible_wall})) {  // There is a risk of creating a blockade
                continue;
            }

            // All conditions met
            map.get_field(CPosition{row, possible_wall})->set_accessibility(false);

            counter++;
        }
    }

    return map;
}


void CGame::surround_map_by_walls(CMap & map) {
    CPosition map_size = map.get_map_size();

    for (size_t idx = 0; idx < map_size.m_y; idx++) {
        map.get_field(CPosition{0, idx})->set_accessibility(false);
        map.get_field(CPosition{map_size.m_x - 1, idx})->set_accessibility(false);
    }

    // Because why not save two iterations
    for (size_t idx = 1; idx < map_size.m_x - 1; idx++) {
        map.get_field(CPosition{idx, 0})->set_accessibility(false);
        map.get_field(CPosition{idx, map_size.m_y - 1})->set_accessibility(false);
    }
}


bool CGame::touches_wall_above(const CMap & map, const CPosition & position) {
    if (position.m_y > 1) {
        if (!map.get_field(CPosition{position.m_x - 1, position.m_y - 1})->is_accessible()) {
            return true;
        }
    }

    if (!map.get_field(CPosition{position.m_x - 1, position.m_y})->is_accessible()) {
        return true;
    }

    if (position.m_y < map.get_map_size().m_y - 2) {
        if (!map.get_field(CPosition{position.m_x - 1, position.m_y + 1})->is_accessible()) {
            return true;
        }
    }

    return false;
}


void CGame::increase_number_of_coins() {
    m_number_of_coins++;
}


bool CGame::there_is_a_coin() const {
    return m_number_of_coins > 0;
}


const CGameSettings & CGame::get_settings() const {
    return m_settings;
}


void CGame::add_static_item() const {
    if (rand() % 100 > m_settings.bonus_chance) {
        return;
    }

    CPosition position = m_map.get_random_valid_position();
    CPosition second_position = m_map.get_random_valid_position();  // In case of teleport
    if (position == CPosition{numeric_limits<size_t>::max(), numeric_limits<size_t>::max()}) {  // There is no place
        return;
    }

    int random = rand() % (NUMBER_OF_STATIC_ITEMS - 1);     // CCoin is not wanted here
    switch (random) {
        case 0:
            m_map.get_field(position)->add_static_object(CCherry{m_settings.bonuses_time});
            break;
        case 1:
            m_map.get_field(position)->add_static_object(CGun{m_settings.bonuses_time});
            break;
        case 2:
            // Second position wouldn't be valid
            if (second_position == CPosition{numeric_limits<size_t>::max(), numeric_limits<size_t>::max()}) {
                break;
            }

            m_map.get_field(position)->add_static_object(CTeleport{second_position, m_settings.bonuses_time});
            m_map.get_field(second_position)->add_static_object(CTeleport{position, m_settings.bonuses_time});

            break;
        default:
            break;
    }
}
