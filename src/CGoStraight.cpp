/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include "CGoStraight.h"

using namespace std;

CPosition CGoStraight::move(const CPosition & starting_position, const EDirection & current_direction,
                            const CPosition & pacman_position, const CMap & map) const {
    if (map.position_is_valid(starting_position + current_direction) && current_direction != EDirection::NONE) {
        return starting_position + current_direction;
    }

    vector<EDirection> possible_directions = get_possible_directions(starting_position, map);

    if (possible_directions.empty()) {
        return starting_position;
    }

    // Returns current position plus one of the possible direction randomly chosen. These directions are valid, this is
    // ensured by the function get_possible_directions
    return starting_position + possible_directions[rand() % possible_directions.size()];
}
