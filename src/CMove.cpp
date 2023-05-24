/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include "CMove.h"
#include "CGoStraight.h"
#include "CHuntPacman.h"

#define NUM_OF_MOVING_MODES 3

using namespace std;

std::vector<EDirection> CMove::get_possible_directions(const CPosition & position, const CMap & map) {
    vector<EDirection> possible_directions;

    if (map.position_is_valid(position + EDirection::DOWN)) {
        possible_directions.emplace_back(EDirection::DOWN);
    }

    if (map.position_is_valid(position + EDirection::LEFT)) {
        possible_directions.emplace_back(EDirection::LEFT);
    }

    if (map.position_is_valid(position + EDirection::UP)) {
        possible_directions.emplace_back(EDirection::UP);
    }

    if (map.position_is_valid(position + EDirection::RIGHT)) {
        possible_directions.emplace_back(EDirection::RIGHT);
    }

    return possible_directions;
}


EDirection CMove::choose_different_direction(const EDirection & unwanted_direction, const CPosition & current_position,
                                             const CMap & map) {
    vector<EDirection> possible_directions = get_possible_directions(current_position, map);

    // I'm stuck
    if (possible_directions.empty()
        || (possible_directions.size() == 1 && possible_directions[0] == unwanted_direction)) {
        return EDirection::NONE;
    }

    // Should not get stuck in a cycle thanks to the condition above
    while (true) {
        EDirection possible_direction = possible_directions[rand() % possible_directions.size()];

        if (possible_direction == unwanted_direction) {
            continue;
        }

        return possible_direction;
    }
}


shared_ptr<CMove> CMove::choose_random_moving_mode() {
    int random = rand() % (NUM_OF_MOVING_MODES - 1);  // One of them is RUN_AWAY which is not wanted

    switch (random) {
        case 0:
            return make_shared<CGoStraight>(CGoStraight{});
        case 1:
            return make_shared<CHuntPacman>(CHuntPacman{});
        default:    // If there would, somehow, be different number, just hunt pacman
            return make_shared<CHuntPacman>(CHuntPacman{});
    }
}
