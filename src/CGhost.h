/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CDynamicObject.h"
#include "CMove.h"

/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost : public CDynamicObject {
  public:
    CGhost(size_t lives, size_t attack_power)
    :   CDynamicObject(lives, attack_power),
        m_moving_mode{} {};


    CGhost(const CGhost & other)
    :    CDynamicObject(other) {
        this->m_moving_mode = other.m_moving_mode->clone();
    }

    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CGhost>(*this);
    }

    void hit_wall() override;

    CPosition get_next_position(const CMap & map, const CPosition & pacman_position) override;

    bool pick_item() override;

    void set_attack_power(size_t new_power) override;

    void set_moving_mode(const CMove & moving_mode);

  private:
    /** @var Object used to determine next position */
    std::unique_ptr<CMove> m_moving_mode;
};
