/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <tuple>
#include "CPosition.h"

using namespace std;

CPosition CPosition::operator+ (const EDirection & direction) const {
    CPosition new_position = *this;

    switch (direction) {
        case EDirection::NONE:
            break;
        case EDirection::UP:
            new_position.m_x -= 1;
            break;
        case EDirection::RIGHT:
            new_position.m_y += 1;
            break;
        case EDirection::DOWN:
            new_position.m_x += 1;
            break;
        case EDirection::LEFT:
            new_position.m_y -= 1;
            break;
    }

    return new_position;
}


CPosition CPosition::operator+= (const EDirection & direction) {
    *this = *this + direction;

    return *this;
}


bool CPosition::operator== (const CPosition & other) const {
    return m_x == other.m_x && m_y == other.m_y;
}


bool CPosition::operator!= (const CPosition & other) const {
    return !(*this == other);
}


bool CPosition::operator< (const CPosition & other) const {
    return tie(m_x, m_y) < tie(other.m_x, other.m_y);
}
