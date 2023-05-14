/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CStaticObject.h"

/**
 * Derived class of CStaticObject representing a coin
 */
class CCoin : public CStaticObject {
  public:
    CCoin(const CPosition & position, size_t time_left)
            :   CStaticObject{position, time_left} {}

    ~CCoin() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCoin>(*this);
    }

    bool pick(CDynamicObject & character, bool can_pick_items) override;
};
