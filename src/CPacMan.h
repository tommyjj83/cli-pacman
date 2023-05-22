/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <set>
//#include "CStaticObject.h"
//#include "CMap.h"
//#include "CField.h"
#include "CObjectsAppearance.h"
#include "EDirection.h"
#include "CPosition.h"

class CMap;
class CField;
class CStaticObject;


/**
 * Derived of CDynamicObject, represents the main protagonist, PacMan
 */
class CPacMan {
  public:
    CPacMan(size_t lives, double speed)
    :   m_lives{lives},
        m_position{},
        m_speed{speed} {};

    CPacMan(const CPacMan & other) = default;

    CPacMan & operator= (const CPacMan & other) = delete;

    ~CPacMan() = default;

    static void print(std::ostream & os, const CObjectsAppearance & appearance);

    /**
     * Picks up an item on a field, that the object is currently located on
     * @returns True, if picking was successful, false otherwise
     */
    bool pick_item();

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

    /**
     * Sets new position of the object. This method can be called without @new_field but be cautious, since this will
     *      change just the position, but the pointer to the field itself will not be changed. This might lead to
     *      undefined behaviour
     * @param[in] new_position New position of the object
     * @param[in] new_field Field, on which the object should be located from now
     */
    void set_position(const CPosition & new_position, const std::weak_ptr<CField> & new_field = std::weak_ptr<CField>());

    /**
     * Position getter
     * @returns Position of this object
     */
    [[nodiscard]] const CPosition & get_position() const;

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
     * This method will determine next position of the object
     * @returns New position of an object
     */
    [[nodiscard]] CPosition get_next_position() const;

    /** @var Flag indicating whether the pacman is hunting */
    bool is_hunting = false;

  private:
    /** @var Number of lives of this object */
    size_t m_lives = 0;
    /** @var Position, where is this object located */
    CPosition m_position;
    /** @var Weak pointer to a filed where is this object located */
    std::weak_ptr<CField> m_field;
    /** @var Direction of this object */
    EDirection m_direction = EDirection::NONE;
    /** @var Score of Pacman */
    size_t m_score = 0;
    /** @var Stores the speed of an object, number can be minimum of 1 */
    double m_speed = 1;
};
