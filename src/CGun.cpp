/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/23/23
 */

#include <ostream>
#include "CGun.h"

using namespace std;

void CGun::print(ostream & os, const CObjectsAppearance & appearance) {
    if (!os) {
        return;
    }

    os << appearance.get_appearance("GUN");
}


bool CGun::pick(CPacMan & pacman) {
    if (!pacman.is_hunting) {
        pacman.is_hunting = true;
        return true;
    }

    return false;
}
