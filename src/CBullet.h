/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CBULLET_H
#define SEMESTRAL_CBULLET_H

#include "CDynamicObject.h"

class CBullet : public CDynamicObject {
    CDynamicObject & move() override;
    void print(std::ostream & os) override;

};


#endif //SEMESTRAL_CBULLET_H
