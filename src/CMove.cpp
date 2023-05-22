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
