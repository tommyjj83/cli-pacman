/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CPosition.h"

CPosition CPosition::operator+ (const EDirection & direction) {
    switch (direction) {
        case EDirection::NONE:
            return *this;
        case EDirection::UP:
            m_x -= 1;
            return *this;
        case EDirection::RIGHT:
            m_y += 1;
            return *this;
        case EDirection::DOWN:
            m_x += 1;
            return *this;
        case EDirection::LEFT:
            m_y -= 1;
            return *this;
    }
}