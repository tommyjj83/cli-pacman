/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CTeleport.h"

void CTeleport::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("TELEPORT");
}

bool CTeleport::pick(CDynamicObject & character) {}

bool CTeleport::use(CDynamicObject & character) {}
