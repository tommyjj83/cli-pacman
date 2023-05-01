/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */


#ifndef SEMESTRAL_CGHOST_H
#define SEMESTRAL_CGHOST_H

#include "CDynamicObject.h"

class CGhost : public CDynamicObject {
  public:
    CDynamicObject & move() override;
    void print(std::ostream & os) override;
};


#endif //SEMESTRAL_CGHOST_H
