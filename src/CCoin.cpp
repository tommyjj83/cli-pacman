/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CCoin.h"

void CCoin::print(std::ostream & os, const CObjectsAppearance & appearance) {
    os << appearance.get_appearance(EObjects::COIN);
}
