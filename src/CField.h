/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <memory>
#include "CDynamicObject.h"
#include "CStaticObject.h"
#include "CObjectsAppearance.h"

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
     * @param[in] object Object that should be placed on this field
     */
    void add_static_object(const CStaticObject & object);

    /**
     * Updates state of the static object on this field. If none found, does nothing.
     */
    void update_static_object();

    /**
     * Adds a dynamic object that is currently located on this field
     * @param[in] object Weak pointer to an object, that should be added
     */
    void add_dynamic_object(std::weak_ptr<CDynamicObject> object);

    /**
     * Deletes a dynamic object that is currently located on this field
     */
    void del_dynamic_object();

    /**
     * Gets a dynamic object that is currently located on this field.
     * @returns Shared pointer to the object currently located on this field, nullptr if no object is on this field
     */
    std::shared_ptr<CDynamicObject> get_dynamic_object();

    /**
     * Prints out the field according to its state
     * @param[in, out] os Output stream to be used
     * @param[in] appearance Object describing appearance of objects
     */
    void print(std::ostream & os, const CObjectsAppearance & appearance) const;

    /**
     * Determines, whether the field is accessible, eg. if its not a wall
     * @returns True, if field is accessible, false otherwise
     */
    [[nodiscard]] bool is_accessible() const;

    /**
     * Handles action, when a item is picked up by a moving object. Only object on this field can pick up an item on
     *      this field. After successful pick up, the object will be deleted
     * @param[in] pacman Pacman which is on the field
     * @return True, if picking was successful, false otherwise
     */
    bool pick_item(CDynamicObject & pacman);

    /**
     * Determines, whether the field is occupied by dynamic, or static object
     * @param[in] dynamic True, if need to check, whether dynamic object is present, false otherwise
     * @return True, if object of given type is present, false otherwise
     */
    [[nodiscard]] bool is_occupied(bool dynamic) const ;

    /**
     * Sets this field to either accessible or not accessible
     * @param[in] accessible True, if field should be accessible, false otherwise
     */
    void set_accessibility(bool accessible);

  private:
    /** @var Static object lying on this field */
    std::unique_ptr<CStaticObject> m_static_object;
    /** @var Dynamic object located on this field */
    std::weak_ptr<CDynamicObject> m_moving_object;
    /** @var Flag representing whether the field is accessible */
    bool m_is_accessible = false;
};
