/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CSTATICOBJECT_H
#define SEMESTRAL_CSTATICOBJECT_H

#include "CPosition.h"
#include "CObjectsAppearance.h"
#include "CDynamicObject.h"
#include <memory>

/**
 * This class represents object, that can appear on the map of the game and has no movement.
 */
class CStaticObject {
  public:
    CStaticObject(const CPosition & position, size_t time_left)
    :   m_position{position},
        m_time_left{time_left} {};

    CStaticObject(const CStaticObject & other) = default;
    CStaticObject & operator= (const CStaticObject & other) = delete;
    virtual ~CStaticObject() = default;

    /**
     * Subtracts from @time_left one point
     * @return True, if the object has more than zero time_left, false if time_left == 0
     */
    bool operator-- ();

    /**
     * This method will print out this object on a map.
     */
    virtual void print(std::ostream & os, const CObjectsAppearance & appearance) = 0;

    /**
     * Clones this object.
     * @returns unique_ptr of this object
     */
    [[nodiscard]] virtual std::unique_ptr<CStaticObject> clone() const = 0;

    /**
     * Takes action, when a @character steps on field with this object
     * @param character Dynamic object that stepped on this static object
     * @returns Returns true if it was picked up, false otherwise
     */
    virtual bool pick(const CDynamicObject & character) = 0;

    /**
     * Handles situation, when this object should be used
     * @param character Character on who this object should be applied
     * @returns Returns true, if it was applied successfully, false otherwise
     */
    virtual bool use(const CDynamicObject & character) = 0;

  private:
    /** @var Time it has left until it will disappear from the map */
    size_t m_time_left;
    /** @var Where does it appear on the map. Stores its position */
    CPosition m_position;
};


#endif //SEMESTRAL_CSTATICOBJECT_H
