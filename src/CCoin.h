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
    explicit CCoin(int time_left)
    :   CStaticObject{time_left} {}

    ~CCoin() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCoin>(*this);
    }

    /**
     * When called, it increases pacman score by one
     * @param[in] pacman Pacman, who should pick up a coin
     * @returns True, if picking up was successful, false otherwise
     */
    bool pick(CPacMan & pacman) override;
};
