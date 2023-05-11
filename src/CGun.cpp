/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CGun.h"

void CGun::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("GUN");
}

bool CGun::pick(CDynamicObject & character) {}

bool CGun::use(CDynamicObject & character) {}

