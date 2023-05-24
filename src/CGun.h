/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/23/23
 */

#pragma once

#include "CStaticObject.h"

/**
 * Derived class from CStaticObject, representing a item that allows pacman to hunt ghosts
 */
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

    /**
     * When called, it changes pacman state to is_hunting = true. If pacman is already hunting, does nothing
     * @param[in] pacman Pacman, who should pick up a gun
     * @returns True, if picking up was successful, false otherwise
     */
    bool pick(CPacMan & pacman) override;
};
