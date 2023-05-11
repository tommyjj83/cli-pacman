/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CDynamicObject.h"

/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost : public CDynamicObject {
  public:
    CGhost(size_t lives, size_t attack_power)
    :   CDynamicObject(lives, attack_power) {};

    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CGhost>(*this);
    }

    void hit_wall() override;

    CPosition get_next_position() override;

    bool pick_item() override;

    void set_attack_power(size_t new_power) override;
};
