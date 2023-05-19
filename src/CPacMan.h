/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <set>
#include "CDynamicObject.h"
#include "CStaticObject.h"
#include "CMap.h"


/**
 * Derived of CDynamicObject, represents the main protagonist, PacMan
 */
class CPacMan : public CDynamicObject {
  public:
    CPacMan(size_t lives, size_t attack_power, double speed)
    :   CDynamicObject(lives, attack_power, speed) {};

    CPacMan(const CPacMan & other) = default;

    CPacMan & operator= (const CPacMan & other) = delete;

    ~CPacMan() override = default;

    CPosition get_next_position(const CMap & map, const CPosition & pacman_position) override;

    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CPacMan>(*this);
    }

    bool pick_item() override;

    void hit_wall() override;

    void set_attack_power(size_t new_power) override;

    /**
     * Changes PacMans direction
     * @param[in] new_direction New PacMans direction
     */
    void change_direction(const EDirection & new_direction);

    /**
     * m_score setter
     * @param[in] new_score New score to be set
     */
    void set_score(size_t new_score);

    /**
     * m_score getter
     * @returns m_score
     */
    [[nodiscard]] size_t get_score() const;

    /** @var Flag indicating whether the pacman is hunting */
    bool is_hunting;

  private:
    /** @var Score of Pacman */
    size_t m_score = 0;
};
