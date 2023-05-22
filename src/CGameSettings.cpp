/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/19/23
 */

#include "CGameSettings.h"

void CGameSettings::initialize_default() {
    ghost_speed = 1.5;
    vulnerable_ghost_speed = 1;
    pacman_speed = 1;
    hunting_pacman_speed = 2;
    hunting_time = 5;
    objects_ttl = 5;
    map_width = 20;
    map_height = 20;
}
