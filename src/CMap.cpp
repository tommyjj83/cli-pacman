/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <utility>
#include <ostream>
#include <limits>
#include "CMap.h"

#define MAX_FIELDS 100

using namespace std;

void CMap::set_map(const std::vector<std::vector<std::shared_ptr<CField>>> & new_map) {
    m_fields = new_map;
}


shared_ptr<CField> CMap::get_field(const CPosition & position) const {
    // Here I assume, that each row has the same size(), and that size_t is unsigned, so not possible to be < 0
    if (position.m_x >= m_fields.size() || position.m_y >= m_fields[0].size()) {
        return nullptr;
    }

    return m_fields[position.m_x][position.m_y];
}


bool CMap::set_field(const CPosition & position, shared_ptr<CField> field_to_add) {
    if (!position_is_valid(position)) {
        return false;
    }

    m_fields[position.m_x][position.m_y] = std::move(field_to_add);

    return true;
}


bool CMap::position_is_valid(const CPosition & position) const {
    // If it's not out of the map
    if (position.m_x >= m_fields.size() || position.m_y >= m_fields[0].size()) {
        return false;
    }

    // If it's accessible
    if (!m_fields[position.m_x][position.m_y]->is_accessible()) {
        return false;
    }

    return true;
}


CPosition CMap::get_random_valid_position() const {
    CPosition possible_position{0, 0};  // Should never be valid, this should always be a wall
    size_t rows_num = m_fields.size(), column_num = m_fields[0].size();
    int counter = 0;

    // This crazy condition just checks that nothing and no-one is on the field and that the field is accessible
    while ((!position_is_valid(possible_position)
           || m_fields[possible_position.m_x][possible_position.m_y]->is_occupied(false)
           || m_fields[possible_position.m_x][possible_position.m_y]->is_occupied(true))
           && counter < MAX_FIELDS) {
        possible_position.m_x = rand() % rows_num;
        possible_position.m_y = rand() % column_num;

        counter++;
    }

    // After MAX_FIELDS tries it just finds some accessible field where to put object
    for (size_t row = 0; row < m_fields.size(); row++) {
        for (size_t column = 0; column < m_fields[row].size(); column++) {
            // This crazy condition just checks that nothing and no-one is on the field and that the field is accessible
            if (position_is_valid(possible_position)
                 && !m_fields[possible_position.m_x][possible_position.m_y]->is_occupied(false)
                 && !m_fields[possible_position.m_x][possible_position.m_y]->is_occupied(true)) {
                return possible_position;
            }
        }
    }

    return CPosition{numeric_limits<size_t>::max(), numeric_limits<size_t>::max()};
}


void CMap::update_static_items() const {
    for (const auto & row : m_fields) {
        for (const auto & field : row) {
            field->update_static_object();
        }
    }
}


CPosition CMap::get_map_size() const {
    return CPosition{m_fields.size(), m_fields[0].size()};
}
