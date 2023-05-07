/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include "CInterface.h"

using namespace std;

void CInterface::print_map(const CMap & map, const CObjectsAppearance & appearance) const {
    map.print(m_os, appearance);
}