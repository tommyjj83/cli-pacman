/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CMap.h"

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

    if (!m_fields[position.m_x][position.m_y]->is_accessible()) {
        return false;
    }

    return true;
}
