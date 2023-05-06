/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CCHERRY_H
#define SEMESTRAL_CCHERRY_H

#include "CStaticObject.h"

/**
 * Derived class of CStaticObject representing a cherry
 */
class CCherry : public CStaticObject {
  public:
    void print(const CObjectsAppearance & appearance) override;
    std::unique_ptr<CStaticObject> clone() const override;
    bool use(const CDynamicObject & character);
    bool pick(const CDynamicObject & character) override;
};


#endif //SEMESTRAL_CCHERRY_H
