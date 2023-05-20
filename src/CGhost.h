/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include "CMove.h"
#include "CRunAway.h"
#include "EMovingModes.h"

/**
 * Derived class of dynamic object, representing a ghost
 */
class CGhost {
  public:
    CGhost(size_t lives, const CMove & normal_moving_mode, double speed)
    :   m_lives{lives},
        m_position{},
        m_speed{speed} {

        m_moving_modes.emplace(EMovingMode::NORMAL, normal_moving_mode.clone());
        m_moving_modes.emplace(EMovingMode::RUN_AWAY, CRunAway{}.clone());

        activate_moving_mode(EMovingMode::NORMAL, speed);
    };

    CGhost(const CGhost & other) {
        m_lives = other.m_lives;
        m_position = other.m_position;
        m_speed = other.m_speed;
        m_is_being_hunted = other.m_is_being_hunted;
        m_moving_mode = other.m_moving_mode->clone();
        for (const auto & mode : other.m_moving_modes) {
            m_moving_modes.emplace(mode.first, mode.second->clone());
        }
    }

    CGhost & operator= (CGhost other) = delete;

    ~CGhost() = default;

    void print(std::ostream & os, const CObjectsAppearance & appearance) const;

    /**
     * Method used to change a moving mode according to a phase in which the ghost should be
     * @param[in] moving_mode Moving mode in which the ghost should be
     * @param[in] speed Speed of the ghost
     */
    void activate_moving_mode(const EMovingMode & moving_mode, double speed);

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
     * This method will determine next position of the object
     * @returns New position of an object
     */
    CPosition get_next_position(const CMap & map, const CPosition & pacman_position);

    /**
     * Sets ghosts lives to 0
     */
    void kill();

    /**
     * Checks is the object is still alive
     * @returns Returns true if there some are lives remaining, false otherwise
     */
    [[nodiscard]] bool is_alive() const;

    /** @var Flag representing whether is the ghost vulnerable or not */
    bool m_is_being_hunted = false;

  private:
    /** @var Number of lives of this object */
    size_t m_lives = 0;
    /** @var Position, where is this object located */
    CPosition m_position{};
    /** @var Weak pointer to a filed where is this object located */
    std::weak_ptr<CField> m_field;
    /** @var Direction of this object */
    EDirection m_direction = EDirection::NONE;
    /** @var Stores the speed of an object, number can be minimum of 1 */
    double m_speed = 1;
    /** @var Object used to determine next position */
    std::unique_ptr<CMove> m_moving_mode;
    /** @var Mapping of phases to mode and speed of the ghost. First in pair being moving mode, second the speed */
    std::map<EMovingMode, std::unique_ptr<CMove>> m_moving_modes;
};
