/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CFIELD_H
#define SEMESTRAL_CFIELD_H

#include "CDynamicObject.h"
#include "CStaticObject.h"
#include "CObjectsAppearance.h"
#include <memory>

/**
 * Class representing one field on the map
 */
class CField {
  public:
    CField() = default;
    CField(const CField & other) {
        m_static_object = other.m_static_object->clone();
        m_moving_object = other.m_moving_object;
        m_is_accessible = other.m_is_accessible;
    }

    CField & operator= (const CField & other) = delete;
    ~CField() = default;


    /**
     * Adds a static object that will be lying on this field
     * @param object Object that should be placed on this field
     */
    void add_static_object(const CStaticObject & object);

    /**
     * Adds a dynamic object that is currently located on this field
     * @param object Object that should be added
     */
    void add_dynamic_object(const CStaticObject & object);

    /**
     * Prints out the field according to its state
     * @param[in, out] os Output stream to be used
     * @param[in] appearance Object describing appearance of objects
     */
    void print(std::ostream os, const CObjectsAppearance & appearance) const;

    /**
     * Determines, whether the field is accessible, eg. if its not a wall
     * @returns True, if field is accessible, false otherwise
     */
    bool is_accessible() const;

  private:
    /** @var Static object lying on this field */
    std::unique_ptr<CStaticObject> m_static_object;
    /** @var Dynamic object located on this field */
    std::weak_ptr<CDynamicObject> m_moving_object;
    /** @var Flag representing whether the field is accessible */
    bool m_is_accessible;
};


#endif //SEMESTRAL_CFIELD_H
