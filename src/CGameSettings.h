/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#pragma once

#include <cstdlib>
#include <algorithm>
#include <string>
#include <ostream>

class CGameSettings {
  public:
    CGameSettings()
    : ghost_speed{120},
      vulnerable_ghost_speed{100},
      pacman_speed{110},
      hunting_pacman_speed{200},
      hunting_time{15},
      bonuses_time{15},
      map_width{20},
      map_height{20},
      bonus_chance{20} {}

    CGameSettings(const CGameSettings & other) = default;

    CGameSettings & operator= (CGameSettings other) {
        std::swap(ghost_speed, other.ghost_speed);
        std::swap(vulnerable_ghost_speed, other.vulnerable_ghost_speed);
        std::swap(pacman_speed, other.pacman_speed);
        std::swap(hunting_pacman_speed, other.hunting_pacman_speed);
        std::swap(hunting_time, other.hunting_time);
        std::swap(bonuses_time, other.bonuses_time);
        std::swap(map_width, other.map_width);
        std::swap(map_height, other.map_height);
        std::swap(bonus_chance, other.bonus_chance);

        return *this;
    }

    ~CGameSettings() = default;

    /**
     * Changes a value of given variable given in to_change. Note, that some values are type size_t, so there will
     *      happen a conversion
     * @param[in] to_change Variable to be changed
     * @param[in] new_value New value to be set
     * @returns True, if change was successful, false otherwise
     */
    bool change_value(const std::string & to_change, int new_value);

    /**
     * Prints out current settings
     * @param[in] os Output stream
     */
    void print(std::ostream & os) const;

    int ghost_speed;
    int vulnerable_ghost_speed;
    int pacman_speed;
    int hunting_pacman_speed;
    int hunting_time;
    int bonuses_time;
    int map_width;
    int map_height;
    int bonus_chance;
};
