/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <ostream>
#include "CTeleport.h"

void CTeleport::print(std::ostream & os, const CObjectsAppearance & appearance) {
    if (!os) {
        return;
    }

    os << appearance.get_appearance("TELEPORT");
}


bool CTeleport::pick(CPacMan & pacman) {
    // Only one parameter is expected, since literally changing the position will be done in CGame::pick_items()
    pacman.set_position(m_second_position);

    return true;
}
