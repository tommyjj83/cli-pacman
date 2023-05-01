/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CDYNAMICOBJECT_H
#define SEMESTRAL_CDYNAMICOBJECT_H

#include "CPosition.h"
#include "EDirection.h"
#include <ostream>


class CDynamicObject {
  public:
    CDynamicObject(int lives, const CPosition & position)
    :   m_lives{lives},
        m_position{position} {};
    CDynamicObject(const CDynamicObject & other) = default;
    CDynamicObject & operator= (const CDynamicObject & other) = delete;
    ~CDynamicObject() = default;

    virtual void print(std::ostream & os) = 0;
    virtual CDynamicObject & move() = 0;
    CDynamicObject & subtract_live();
    CDynamicObject & add_live();

  protected:
    int m_lives;
    CPosition m_position;
    EDirection m_direction = EDirection::NONE;
};


#endif //SEMESTRAL_CDYNAMICOBJECT_H
