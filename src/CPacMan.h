/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CPACMAN_H
#define SEMESTRAL_CPACMAN_H

#include "CDynamicObject.h"
#include "CStaticItem.h"
#include <map>

class CPacMan : public CDynamicObject {
  public:
    CPacMan(int lives, const CPosition & position)
    :   CDynamicObject(lives, position),
        m_items{} {};
    CPacMan(const CPacMan & other) = default;
    CPacMan & operator= (const CPacMan & other) = delete;
    ~CPacMan() = default;

    CDynamicObject & move() override;
    void print(std::ostream & os) override;

  private:
    std::map<std::string, CStaticItem> m_items;
};


#endif //SEMESTRAL_CPACMAN_H
