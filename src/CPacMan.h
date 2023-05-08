/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CPACMAN_H
#define SEMESTRAL_CPACMAN_H

#include "CDynamicObject.h"
#include "CStaticObject.h"
#include <map>

/**
 * Derived of CDynamicObject, represents the main protagonist, PacMan
 */
class CPacMan : public CDynamicObject {
  public:
    CPacMan(int lives, const CPosition & position)
    :   CDynamicObject(lives, position),
        m_items{} {};
    CPacMan(const CPacMan & other) = default;
    CPacMan & operator= (const CPacMan & other) = delete;
    ~CPacMan() = default;

    CPosition get_next_position() override;

    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CPacMan>(*this);
    }

    bool pick_item() override;

    void hit_wall() override;

    void set_attack_power(size_t new_power) override;

    /**
     * Changes PacMans direction
     * @param new_direction New PacMans direction
     */
    void change_direction(const EDirection & new_direction);

    /**
     * Checks if PacMan has a gun, and if so deletes it from items and uses it
     * @returns True, if there was a gun, false otherwise
     */
    bool shoot();

  private:
    /** @var CStatic items that are held by PacMan and can be used later */
    std::multimap<std::string, std::unique_ptr<CStaticObject>> m_items;
};


#endif //SEMESTRAL_CPACMAN_H
