/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#include "CGameSettings.h"

using namespace std;

void CGameSettings::initialize_default() {
    ghost_speed = 120;
    vulnerable_ghost_speed = 100;
    pacman_speed = 110;
    hunting_pacman_speed = 200;
    hunting_time = 15;
    objects_ttl = 15;
    map_width = 20;
    map_height = 20;
    bonus_chance = 20;
}


bool CGameSettings::change_value(const string & to_change, int new_value) {
    string to_set = to_change;
    transform(to_set.begin(), to_set.end(), to_set.begin(), ::toupper);

    if (to_set == "BONUS_CHANCE") {
        if (new_value < 0 || new_value > 100) {
            return false;
        }

        bonus_chance = new_value;
    } else if (to_set == "GHOST_SPEED") {
        if (new_value > 300 || new_value < 100) {
            return false;
        }

        ghost_speed = new_value;
    } else if (to_set == "VULNERABLE_GHOST_SPEED") {
        if (new_value > 300 || new_value < 100) {
            return false;
        }

        vulnerable_ghost_speed = new_value;
    } else if (to_set == "PACMAN_SPEED") {
        if (new_value > 300 || new_value < 100) {
            return false;
        }

        pacman_speed = new_value;
    } else if (to_set == "HUNTING_PACMAN_SPEED") {
        if (new_value > 300 || new_value < 100) {
            return false;
        }

        hunting_pacman_speed = new_value;
    } else if (to_set == "HUNTING_TIME") {
        if (new_value < 0) {
            return false;
        }

        hunting_time = new_value;
    } else if (to_set == "OBJECTS_TTL") {
        if (new_value < 1) {
            return false;
        }

        objects_ttl = new_value;
    } else if (to_set == "MAP_WIDTH") {
        if (new_value < 10 || new_value > 80) {
            return false;
        }

        map_width = new_value;
    } else if (to_set == "MAP_HEIGHT") {
        if (new_value < 10 || new_value > 80) {
            return false;
        }

        map_height = new_value;
    } else {
        return false;
    }

    return true;
}
