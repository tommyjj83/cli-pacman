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
    CCherry(const CPosition & position, size_t time_left)
    :   CStaticObject{position, time_left} {}

    ~CCherry() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCherry>(*this);
    }

    bool use(CDynamicObject & character) override;

    bool pick(CDynamicObject & character) override;
};
