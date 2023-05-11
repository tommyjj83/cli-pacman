/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CCherry.h"

void CCherry::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("CHERRY");
}

bool CCherry::use(CDynamicObject & character) {
    return false;
}

bool CCherry::pick(CDynamicObject & character) {
    return false;
}

