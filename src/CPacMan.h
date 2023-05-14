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
    CPacMan(size_t lives, size_t attack_power)
    :   CDynamicObject(lives, attack_power),
        m_items{} {};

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
     * Checks if PacMan has a gun, and if so deletes it from items and uses it
     * @returns True, if there was a gun, false otherwise
     */
    bool shoot();

    /**
     * Adds usable item to inventory
     * @param[in] name Name of the usable item
     * @returns This object
     */
    CPacMan & add_usable_item(const std::string & name);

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

  private:
    /** @var CStatic items that are held by PacMan and can be used later */
    std::multiset<std::string> m_items;
    /** @var Score of Pacman */
    size_t m_score = 0;
};
