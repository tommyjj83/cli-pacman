/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CGAME_H
#define SEMESTRAL_CGAME_H

#include "CMap.h"
#include "CDynamicObject.h"
#include <vector>
#include <memory>

/**
 * Class representing a single game
 */
class CGame {
  public:
    CGame() = default;
    CGame(const CGame & other) = default;
    CGame & operator= (const CGame & other) = delete;
    ~CGame() = default;

  private:
    /** @var A map on which the game is happening */
    CMap m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<CDynamicObject> m_moving_objects;
};


#endif //SEMESTRAL_CGAME_H
