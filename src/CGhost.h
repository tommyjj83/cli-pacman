/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CDynamicObject.h"
#include "CMove.h"
#include "CRunAway.h"
#include "EMovingModes.h"


/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost : public CDynamicObject {
  public:
    CGhost(size_t lives, size_t attack_power, const CMove & normal_moving_mode, double speed)
    :   CDynamicObject(lives, attack_power, speed) {

        m_moving_modes.emplace(EMovingMode::NORMAL, normal_moving_mode.clone());
        m_moving_modes.emplace(EMovingMode::RUN_AWAY, CRunAway{}.clone());

        activate_moving_mode(EMovingMode::NORMAL, speed);
    };

    CGhost(const CGhost & other)
    :    CDynamicObject(other) {}

    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CGhost>(*this);
    }

    void hit_wall() override;

    CPosition get_next_position(const CMap & map, const CPosition & pacman_position) override;

    bool pick_item() override;

    void set_attack_power(size_t new_power) override;

    /**
     * Method used to change a moving mode according to a phase in which the ghost should be
     * @param[in] moving_mode Moving mode in which the ghost should be
     * @param[in] speed Speed of the ghost
     */
    void activate_moving_mode(const EMovingMode & moving_mode, double speed);

    /** @var Flag representing whether is the ghost vulnerable or not */
    bool m_is_vulnerable = false;

  private:
    /** @var Object used to determine next position */
    std::unique_ptr<CMove> m_moving_mode;
    /** @var Mapping of phases to mode and speed of the ghost. First in pair being moving mode, second the speed */
    std::map<EMovingMode, std::unique_ptr<CMove>> m_moving_modes;
};
