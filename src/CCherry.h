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
    explicit CCherry(int time_left)
    :   CStaticObject{time_left} {}

    ~CCherry() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CCherry>(*this);
    }

    /**
     * When called, it increases pacman lives by one
     * @param[in] pacman Pacman, who should pick up a cherry
     * @returns True, if picking up was successful, false otherwise
     */
    bool pick(CPacMan & character) override;
};
