/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include "CMove.h"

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
