/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */


#ifndef SEMESTRAL_CGHOST_H
#define SEMESTRAL_CGHOST_H

#include "CDynamicObject.h"

/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost : public CDynamicObject {
  public:
    void print(std::ostream & os, const CObjectsAppearance & appearance) const override;

    [[nodiscard]] std::shared_ptr<CDynamicObject> clone() const override {
        return std::make_shared<CGhost>(*this);
    }

    void hit_wall() override;

    CPosition get_next_position() override;

    bool pick_item() override;

    void set_attack_power(size_t new_power) override;
};


#endif //SEMESTRAL_CGHOST_H
