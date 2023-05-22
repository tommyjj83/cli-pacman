/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CStaticObject.h"
#include "CPosition.h"

/**
 * Derived of CStaticObject, represents the teleport
 */
class CTeleport : public CStaticObject {
  public:
    CTeleport(const CPosition & first_position, const CPosition & second_position, size_t time_left)
    :   CStaticObject(time_left),
        m_position{first_position},
        m_second_position{second_position} {};

    ~CTeleport() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CTeleport>(*this);
    }

    bool pick(CPacMan & pacman) override;

  private:
    /** @var Stores the position this teleport. */
    CPosition m_position;
    /** @var Stores the second end of this teleport. */
    CPosition m_second_position;
};
