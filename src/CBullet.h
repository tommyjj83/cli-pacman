/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CDynamicObject.h"

/**
 * Derived class of CStaticObject representing a bullet
 */
class CBullet : public CDynamicObject {
  public:
    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CBullet>(*this);
    }

    CPosition get_next_position() override;

    bool pick_item() override;

    void hit_wall() override;

    void set_attack_power(size_t new_power) override;
};
