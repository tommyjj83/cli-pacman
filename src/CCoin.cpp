/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
#include "CCoin.h"
#include "CPacMan.h"

void CCoin::print(std::ostream & os, const CObjectsAppearance & appearance) {
    if (!os) {
        return;
    }

    os << appearance.get_appearance("COIN");
}


bool CCoin::pick(CPacMan & pacman) {
    pacman.set_score(pacman.get_score() + 1);

    return true;
}

