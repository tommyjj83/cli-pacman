/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CBULLET_H
#define SEMESTRAL_CBULLET_H

#include "CDynamicObject.h"

/**
 * Derived class of CStaticObject representing a bullet
 */
class CBullet : public CDynamicObject {
    CPosition move() override;
    void print(std::ostream & os) override;
};


#endif //SEMESTRAL_CBULLET_H
