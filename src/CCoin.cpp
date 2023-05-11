/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CCoin.h"

void CCoin::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("COIN");
}


bool CCoin::use(CDynamicObject & character) {
    return false;
}


bool CCoin::pick(CDynamicObject & character) {
    return false;
}

