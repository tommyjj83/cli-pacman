/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#include <cstring>
#include "CGameSettings.h"

using namespace std;

void CGameSettings::initialize_default() {
    ghost_speed = 1.2;
    vulnerable_ghost_speed = 1;
    pacman_speed = 1.1;
    hunting_pacman_speed = 2;
    hunting_time = 5;
    objects_ttl = 5;
    map_width = 20;
    map_height = 20;
}


bool CGameSettings::change_value(const string & to_change, double new_value) {
    string to_set = to_change;
    transform(to_set.begin(), to_set.end(), to_set.begin(), ::toupper);

    if (to_set == "GHOST_SPEED") {
        if (new_value > 3 || new_value < 1) {
            return false;
        }
        ghost_speed = new_value;
    } else if (to_set == "VULNERABLE_GHOST_SPEED") {
        if (new_value > 3 || new_value < 1) {
            return false;
        }
        vulnerable_ghost_speed = new_value;
    } else if (to_set == "PACMAN_SPEED") {
        if (new_value > 3 || new_value < 1) {
            return false;
        }
        pacman_speed = new_value;
    } else if (to_set == "HUNTING_PACMAN_SPEED") {
        if (new_value > 3 || new_value < 1) {
            return false;
        }
        hunting_pacman_speed = new_value;
    } else if (to_set == "HUNTING_TIME") {
        if (new_value < 1) {
            return false;
        }
        hunting_time = static_cast<size_t>(new_value);
    } else if (to_set == "OBJECTS_TTL") {
        if (new_value < 1) {
            return false;
        }
        objects_ttl = static_cast<size_t>(new_value);
    } else if (to_set == "MAP_WIDTH") {
        if (new_value < 10 || new_value > 80) {
            return false;
        }
        map_width = static_cast<size_t>(new_value);
    } else if (to_set == "MAP_HEIGHT") {
        if (new_value < 10 || new_value > 80) {
            return false;
        }
        map_height = static_cast<size_t>(new_value);
    } else {
        return false;
    }

    return true;
}
