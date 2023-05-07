/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CCOIN_H
#define SEMESTRAL_CCOIN_H

#include "CStaticObject.h"

/**
 * Derived class of CStaticObject representing a coin
 */
class CCoin : public CStaticObject {
  public:
    void print(std::ostream & os, const CObjectsAppearance & appearance) override;
    std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCoin>(*this);
    }
    bool use(const CDynamicObject & character) override;
    bool pick(const CDynamicObject & character) override;
};


#endif //SEMESTRAL_CCOIN_H
