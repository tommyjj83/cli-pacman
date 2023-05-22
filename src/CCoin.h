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
    explicit CCoin(size_t time_left)
    :   CStaticObject{time_left} {}

    ~CCoin() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCoin>(*this);
    }

    bool pick(CPacMan & pacman) override;
};
