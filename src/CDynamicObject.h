/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CDYNAMICOBJECT_H
#define SEMESTRAL_CDYNAMICOBJECT_H

#include "CPosition.h"
#include "EDirection.h"
#include "CField.h"
#include "CObjectsAppearance.h"
#include <ostream>
#include <memory>

/**
 * Class representing dynamic object, that can appear on the map and is able to move
 */
class CDynamicObject {
  public:
    CDynamicObject(size_t lives, const CPosition & position)
    :   m_lives{lives},
        m_position{position} {};
    CDynamicObject(const CDynamicObject & other) = default;
    CDynamicObject & operator= (const CDynamicObject & other) = delete;
    virtual ~CDynamicObject() = default;

    /**
     * This method will print out this object on a map.
     */
    virtual void print(std::ostream & os) = 0;

    /**
     * This method will determine next position of the object
     * @returns New position of an object
     */
    virtual CPosition move() = 0;

    /**
     * Subtracts one live
     */
    void subtract_live();

    /**
     * Adds one live
     */
    void add_live();

  protected:
    /** @var Number of lives of this object */
    size_t m_lives;
    /** @var Position, where is this object located */
    CPosition m_position;
    /** @var Weak pointer to a filed where is this object located */
    std::weak_ptr<CField> m_field;
    /** @var direction of this object */
    EDirection m_direction = EDirection::NONE;
};


#endif //SEMESTRAL_CDYNAMICOBJECT_H
