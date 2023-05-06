/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */


#ifndef SEMESTRAL_CGHOST_H
#define SEMESTRAL_CGHOST_H

#include "CDynamicObject.h"

/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost : public CDynamicObject {
  public:
    CPosition move() override;
    void print(std::ostream & os) override;
};


#endif //SEMESTRAL_CGHOST_H
