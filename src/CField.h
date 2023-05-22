/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <memory>
#include "CStaticObject.h"
#include "CObjectsAppearance.h"

/**
 * Class representing one field on the map
 */
class CField {
  public:
    CField()
    :   m_has_someone_on{false},
        m_is_accessible{false} {};

    CField(const CField & other) {
        if (other.m_static_object != nullptr) {
            m_static_object = other.m_static_object->clone();
        } else {
            m_static_object = nullptr;
        }

        m_is_accessible = other.m_is_accessible;
        m_has_someone_on = other.m_has_someone_on;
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
     * Prints out the field according to its state
     * @param[in, out] os Output stream to be used
     * @param[in] appearance Object describing appearance of objects
     * @returns True, if printing was successful, false otherwise
     *      False will be returned, if there is someone on the field, which cannot be printed from field
     */
    bool print(std::ostream & os, const CObjectsAppearance & appearance) const;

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
    bool pick_item(CPacMan & pacman);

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

    /** @var Flag representing whether ghost or pacman are on this field */
    bool m_has_someone_on;

  private:
    /** @var Static object lying on this field */
    std::unique_ptr<CStaticObject> m_static_object;
    /** @var Flag representing whether the field is accessible (if its wall or not) */
    bool m_is_accessible;
};
