/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CGun.h"
#include "CPacMan.h"

void CGun::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("GUN");
}

bool CGun::pick(CDynamicObject & character, bool can_pick_items) {
    // Only pacman can pick up items
    if (can_pick_items) {
        auto pacman = dynamic_cast<CPacMan &>(character);

        pacman.add_usable_item("GUN");

        return true;
    }

    return false;
}

