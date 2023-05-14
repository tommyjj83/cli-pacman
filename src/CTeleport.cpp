/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CTeleport.h"

void CTeleport::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance("TELEPORT");
}


bool CTeleport::pick(CDynamicObject & character, bool can_pick_items) {
    // Here it doesn't care about can_pick_items, because all items can teleport
    // Only one parameter is expected, since literally changing the position will be done in CGame::pick_items()
    character.set_position(m_second_position);

    return true;
}
