/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CMap.h"

#define MAX_FIELDS 100

#include <utility>

using namespace std;

void CMap::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    for (const auto & m_field : m_fields) {
        for (size_t horizontal = 0; horizontal < m_fields[0].size(); horizontal++) {
            m_field[horizontal]->print(os, appearance);
        }

        os << '\n';
    }
}


CField & CMap::get_field(const CPosition & position) const {
    // Here I assume, that each row has the same size(), and that size_t is unsigned, so not possible to be < 0
    if (position.m_x >= m_fields.size() || position.m_y >= m_fields[0].size()) {
        throw out_of_range("Map indexes out of range.");
    }

    return *m_fields[position.m_x][position.m_y];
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


bool CMap::set_random_valid_position(shared_ptr<CDynamicObject> & object) const {
    CPosition possible_position{0, 0};  // Should never be valid, this should always be a wall
    size_t rows_num = m_fields.size(), column_num = m_fields[0].size();
    int counter = 0;

    while (!position_is_valid(possible_position) && counter < MAX_FIELDS) {
        possible_position.m_x = rand() % rows_num;
        possible_position.m_y = rand() % column_num;

        counter++;
    }

    // Depends on if it jumped out of the loop due to finding accessible filed or exceeding the counter
    if (position_is_valid(possible_position)) {
        get_field(object->get_position()).del_dynamic_object();

        object->set_position(possible_position, get_field(possible_position));
        get_field(object->get_position()).add_dynamic_object(object);

        return true;
    }

    // After MAX_FIELDS tries it just finds some accessible field where to put object
    for (size_t row = 0; row < m_fields.size(); row++) {
        for (size_t column = 0; column < m_fields[row].size(); column++) {
            if (!m_fields[row][column]->is_accessible()) {
                continue;
            }

            get_field(object->get_position()).del_dynamic_object();

            object->set_position(CPosition{row, column}, m_fields[row][column]);
            m_fields[row][column]->add_dynamic_object(object);

            return true;

        }
    }

    return false;
}

void CMap::update_static_items() const {
    for (const auto & row : m_fields) {
        for (const auto & field : row) {
            field->update_static_object();
        }
    }
}
