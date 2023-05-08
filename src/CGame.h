/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CGAME_H
#define SEMESTRAL_CGAME_H

#include "CMap.h"
#include "CDynamicObject.h"
#include "CPacMan.h"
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

    /**
     * m_map getter
     * @returns Returns m_map
     */
    [[nodiscard]] const CMap & get_map() const {
        return m_map;
    }

    /**
     * Function handles updates after every round
     */
    void update();

    /** @var Pointer to the main character */
    std::shared_ptr<CPacMan> m_pacman;

  private:
    /** @var A map on which the game is happening */
    CMap m_map;
    /** @var A vector storing CDynamicObjects that are currently present in the game */
    std::vector<std::shared_ptr<CDynamicObject>> m_moving_objects;

    /**
     * Function deletes inactive objects from @m_moving_objects
     */
    void delete_inactive();

    /**
     * Function that handles picking up items
     */
    void pick_items();

    /**
     * Function that handles objects new positions after every round
     */
    void update_positions();

    /**
     * Function that handles collision of two objects
     */
    static void collision(CDynamicObject & first, CDynamicObject & second) ;

    static void swap_positions(CDynamicObject & first, CDynamicObject & second) ;
};


#endif //SEMESTRAL_CGAME_H
