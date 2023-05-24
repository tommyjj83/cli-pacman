/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
#include "CCherry.h"

void CCherry::print(std::ostream & os, const CObjectsAppearance & appearance) {
    if (!os) {
        return;
    }

    os << appearance.get_appearance("CHERRY");
}


bool CCherry::pick(CPacMan & character) {
    character.add_live();

    return true;
}
