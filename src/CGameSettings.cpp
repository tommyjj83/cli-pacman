/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#include <iomanip>
#include "CGameSettings.h"

using namespace std;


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
    } else if (to_set == "BONUSES_TIME") {
        if (new_value < 1) {
            return false;
        }

        bonuses_time = new_value;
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


void CGameSettings::print(ostream & os) const {
    if (!os) {
        return;
    }

    os << "Settings: " << endl;
    os << "\tGHOST_SPEED: " << setprecision(3) << ghost_speed << endl;
    os << "\tVULNERABLE_GHOST_SPEED: " << setprecision(3) << vulnerable_ghost_speed << endl;
    os << "\tPACMAN_SPEED: " << setprecision(3) << pacman_speed << endl;
    os << "\tHUNTING_PACMAN_SPEED: " << setprecision(3) << hunting_pacman_speed << endl;
    os << "\tHUNTING_TIME: " << hunting_time << endl;
    os << "\tBONUSES_TIME: " << bonuses_time << endl;
    os << "\tBONUS_CHANCE: " << bonus_chance << endl;
    os << "\tMAP_HEIGHT: " << map_height << endl;
    os << "\tMAP_WIDTH: " << map_width << endl;
}
