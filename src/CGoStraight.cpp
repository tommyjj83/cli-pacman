/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include "CGoStraight.h"

using namespace std;

CPosition CGoStraight::move(const CPosition & current_position, const EDirection & current_direction,
                            const CPosition & pacman_position, const CMap & map) const {
    if (map.position_is_valid(current_position + current_direction)) {
        return current_position + current_direction;
    }

    vector<EDirection> possible_directions = get_possible_directions(current_position, map);

    if (possible_directions.empty()) {
        return current_position;
    }

    // Returns current position plus one of the possible direction randomly chosen. These directions are valid, this is
    // ensured by the function get_possible_directions
    return current_position + possible_directions[rand() % possible_directions.size()];
}
