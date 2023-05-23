/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#pragma once

#include <cstdlib>
#include <algorithm>
#include <string>


class CGameSettings {
  public:
    CGameSettings()
    :   ghost_speed{1.2},
        vulnerable_ghost_speed{1},
        pacman_speed{1.1},
        hunting_pacman_speed{2},
        hunting_time{5},
        objects_ttl{5},
        map_width{20},
        map_height{20} {}

    CGameSettings(const CGameSettings & other) = default;

    CGameSettings & operator= (CGameSettings other) {
        std::swap(ghost_speed, other.ghost_speed);
        std::swap(vulnerable_ghost_speed, other.vulnerable_ghost_speed);
        std::swap(pacman_speed, other.pacman_speed);
        std::swap(hunting_pacman_speed, other.hunting_pacman_speed);
        std::swap(hunting_time, other.hunting_time);
        std::swap(objects_ttl, other.objects_ttl);
        std::swap(map_width, other.map_width);
        std::swap(map_height, other.map_height);

        return *this;
    }

    ~CGameSettings() = default;

    /**
     * Initializes all variables with default values
     */
    void initialize_default();

    /**
     * Changes a value of given variable given in to_change. Note, that some values are type size_t, so there will
     *      happen a conversion
     * @param[in] to_change Variable to be changed
     * @param[in] new_value New value to be set
     * @returns True, if change was successful, false otherwise
     */
    bool change_value(const std::string & to_change, double new_value);

    double ghost_speed;
    double vulnerable_ghost_speed;
    double pacman_speed;
    double hunting_pacman_speed;
    size_t hunting_time;
    size_t objects_ttl;
    size_t map_width;
    size_t map_height;
};
