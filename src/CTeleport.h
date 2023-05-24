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
    CTeleport(const CPosition & second_position, int time_left)
    :   CStaticObject(time_left),
        m_second_position{second_position} {};

    ~CTeleport() override = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) override;

    [[nodiscard]] std::unique_ptr<CStaticObject> clone() const override {
        return std::make_unique<CTeleport>(*this);
    }

    /**
     * When called, it changes pacman position to position of second end of the teleport
     * @param[in] pacman Pacman, who should teleport
     * @returns True, if picking up was successful, false otherwise
     */
    bool pick(CPacMan & pacman) override;

  private:
    /** @var Stores the second end of this teleport. */
    CPosition m_second_position;
};
