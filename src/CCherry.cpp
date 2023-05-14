/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CCherry.h"

void CCherry::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("CHERRY");
}


bool CCherry::pick(CDynamicObject & character, bool can_pick_items) {
    if (can_pick_items) {
        character.add_live();

        return true;
    }

    return false;
}
