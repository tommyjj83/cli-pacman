/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CStaticObject.h"

bool CStaticObject::operator--() {
    m_time_left -= m_time_left == 0 ? 0 : 1;

    return m_time_left != 0;
}

CStaticObject::operator bool() const {
    return m_time_left > 0;
}
