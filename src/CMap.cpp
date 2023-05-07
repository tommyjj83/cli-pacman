/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CMap.h"

using namespace std;

void CMap::print(std::ostream & os, const CObjectsAppearance & appearance) const {
    for (size_t vertical = 0; vertical < m_fields.size(); vertical++) {
        for (size_t horizontal = 0; horizontal < m_fields[0].size(); horizontal++) {
            m_fields[vertical][horizontal]->print(os, appearance);
        }

        os << '\n';
    }
}


CField & CMap::get_field(const CPosition & position) {
    // Here I assume, that each row has the same size(), and that size_t is unsigned, so not possible to be < 0
    if (position.m_x >= m_fields.size() || position.m_y >= m_fields[0].size()) {
        throw out_of_range("Map indexes out of range.");
    }

    return *m_fields[position.m_x][position.m_y];
}
