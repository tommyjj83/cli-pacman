/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/23/23
 */

#pragma once

#include "CStaticObject.h"

class CGun : public CStaticObject {
  public:
    explicit CGun(int time_left)
    :   CStaticObject(time_left) {}

    CGun(const CGun & other) = default;

    CGun & operator= (CGun other) = delete;

    ~CGun() override = default;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CGun>(*this);
    }

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    bool pick(CPacMan & pacman) override;
};
