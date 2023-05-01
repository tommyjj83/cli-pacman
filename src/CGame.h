/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CGAME_H
#define SEMESTRAL_CGAME_H

#include "CMap.h"
#include "CDynamicObject.h"
#include <vector>

class CGame {

  private:
    CMap m_map;
    std::vector<CDynamicObject> m_moving_objects;
};


#endif //SEMESTRAL_CGAME_H
