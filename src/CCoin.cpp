/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CCoin.h"
#include "CPacMan.h"

void CCoin::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("COIN");
}


bool CCoin::pick(CDynamicObject & character, bool can_pick_items) {
    // Only pacman can pick up items
    if (can_pick_items) {
        auto pacman = dynamic_cast<CPacMan &>(character);

        pacman.set_score(pacman.get_score() + 1);

        return true;
    }

    return false;
}

