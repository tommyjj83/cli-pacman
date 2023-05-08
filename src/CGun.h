/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CStaticObject.h"

/**
 * Derived class of static object representing a gun
 */
class CGun : public CStaticObject {
  public:
    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CGun>(*this);
    }

    bool pick(CDynamicObject & character) override;

    bool use(CDynamicObject & character) override;
};
