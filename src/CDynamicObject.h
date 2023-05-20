/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <memory>
#include <ostream>
#include "CPosition.h"
#include "EDirection.h"
#include "CField.h"
#include "CObjectsAppearance.h"
#include "CMap.h"


/**
 * Class representing dynamic object, that can appear on the map and is able to move
 */
class CDynamicObject {
  public:
    CDynamicObject(size_t lives, size_t attack_power, double speed)
    :   m_lives{lives},
        m_position{},
        m_attack_power{attack_power},
        m_speed{speed} {};

    CDynamicObject(const CDynamicObject & other) = default;

    CDynamicObject & operator= (const CDynamicObject & other) = default;

    virtual ~CDynamicObject() = default;

    virtual void print(std::ostream & os, const CObjectsAppearance & appearance) const = 0;

    [[nodiscard]] virtual std::shared_ptr<CDynamicObject> clone() const = 0;

    /**
     * This method will determine next position of the object
     * @returns New position of an object
     */
    virtual CPosition get_next_position(const CMap & map, const CPosition & pacman_position) = 0;

    /**
     * Subtracts one live
     * @returns True, if there are still some lives remaining, false otherwise
     */
    bool subtract_live();

    /**
     * Adds one live
     */
    void add_live();

    /**
     * Checks is the object is still alive
     * @returns Returns true if there some are lives remaining, false otherwise
     */
    [[nodiscard]] bool is_alive() const;

    /**
     * Picks up an item on a field, that the object is currently located on
     * @returns True, if picking was successful, false otherwise
     */
    virtual bool pick_item() = 0;

    /**
     * Handles situation, when an object hits a wall
     */
    virtual void hit_wall() = 0;

    /**
     * Changes objects direction
     */
    void change_direction(const EDirection & new_direction);

    /**
     * Sets new position of the object. This method can be called without @new_field but be cautious, since this will
     *      change just the position, but the pointer to the field itself will not be changed. This might lead to
     *      undefined behaviour
     * @param[in] new_position New position of the object
     * @param[in] new_field Field, on which the object should be located from now
     */
    void set_position(const CPosition & new_position, std::weak_ptr<CField> new_field = std::weak_ptr<CField>());

    /**
     * Position getter
     * @returns Position of this object
     */
    [[nodiscard]] const CPosition & get_position() const;

    /**
     * Attack power setter
     * @param[in] new_power New value of attack power
     */
    virtual void set_attack_power(size_t new_power) = 0;

    /**
     * Attack power getter
     * @returns Returns attack power of this object
     */
    [[nodiscard]] size_t get_attack_power() const;

    /**
     * Speed setter
     * @param[in] new_speed New speed to be set
     */
    void set_speed(double new_speed);

    /**
     * Speed getter
     * @returns Speed of the object
     */
    [[nodiscard]] double get_speed() const;

  protected:
    /** @var Number of lives of this object */
    size_t m_lives = 0;
    /** @var Position, where is this object located */
    CPosition m_position;
    /** @var Weak pointer to a filed where is this object located */
    std::weak_ptr<CField> m_field;
    /** @var Direction of this object */
    EDirection m_direction = EDirection::NONE;
    /** @var Describes how powerful attack does the object have. Object with higher power deals damage
     * Default is Pacman 1, ghosts 2*/
    size_t m_attack_power;
    /** @var Stores the speed of an object, number can be minimum of 1 */
    double m_speed = 1;
};
