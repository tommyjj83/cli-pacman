/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CPACMAN_H
#define SEMESTRAL_CPACMAN_H

#include "CDynamicObject.h"
#include "CStaticObject.h"
#include <map>

/**
 * Derived of CDynamicObject, represents the main protagonist, PacMan
 */
class CPacMan : public CDynamicObject {
  public:
    CPacMan(int lives, const CPosition & position)
    :   CDynamicObject(lives, position),
        m_items{} {};
    CPacMan(const CPacMan & other) = default;
    CPacMan & operator= (const CPacMan & other) = delete;
    ~CPacMan() = default;

    CPosition move() override;
    void print(std::ostream & os) override;

  private:
    /** @var CStatic items that are held by PacMan and can be used later */
    std::map<std::string, CStaticObject> m_items;
};


#endif //SEMESTRAL_CPACMAN_H
