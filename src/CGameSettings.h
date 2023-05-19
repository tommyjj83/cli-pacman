/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#pragma once

#include <cstdlib>

class CGameSettings {
  public:
    CGameSettings() {
        initialize_default();
    };

    CGameSettings(const CGameSettings & other) = default;

    CGameSettings & operator= (CGameSettings other) = delete;

    ~CGameSettings() = default;

    /**
     * Initializes all variables with default values
     */
    void initialize_default();

    double ghost_speed{};
    double vulnerable_ghost_speed{};
    double pacman_speed{};
    double hunting_pacman_speed{};
    size_t hunting_time{};
    size_t objects_ttl{};
};
