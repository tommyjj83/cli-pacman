/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include "CInterface.h"

using namespace std;

void CInterface::print_map(const CMap & map) const {
    map.print(m_os, m_appearance);
}


CObjectsAppearance CInterface::get_appearance() {
    return m_appearance;
}
