/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CStaticObject.h"

/**
 * Derived class of CStaticObject representing a cherry
 */
class CCherry : public CStaticObject {
  public:
    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCherry>(*this);
    }

    bool use(CDynamicObject & character);

    bool pick(CDynamicObject & character) override;
};
