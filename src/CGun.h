/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CGUN_H
#define SEMESTRAL_CGUN_H

#include "CStaticObject.h"

/**
 * Derived class of static object representing a gun
 */
class CGun : public CStaticObject {
  public:
    CGun(const CPosition & position, size_t time_left)
    : CStaticObject(position, time_left) {}

    void print(const CObjectsAppearance & appearance) override;
    std::unique_ptr<CStaticObject> clone() const override;
    bool pick(const CDynamicObject & character) override;
    bool use(const CDynamicObject & character) override;
};


#endif //SEMESTRAL_CGUN_H
