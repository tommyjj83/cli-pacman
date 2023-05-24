/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include <queue>
#include <set>
#include "CHuntPacman.h"

using namespace std;

CPosition CHuntPacman::move(const CPosition & starting_position, const EDirection & current_direction,
                            const CPosition & pacman_position, const CMap & map) const {
    if (starting_position == pacman_position) {
        return starting_position;
    }

    queue<CNode> ways_to_go;
    set<CPosition> already_explored;
    already_explored.emplace(starting_position);

    vector<EDirection> possible_directions = get_possible_directions(starting_position, map);

    // Here, first nodes are initialized. If pacman is right next to us, return his position. Else add this position to
    // the queue
    for (const auto & direction : possible_directions) {
        if (starting_position + direction == pacman_position) {
            return pacman_position;
        }

        // Here the position couldn't be already explored

        ways_to_go.emplace(starting_position + direction, direction);
    }

    // Main logic of the algorithm
    while (!ways_to_go.empty()) {
        // Load possible ways which to go from next field on the queue
        CNode position = ways_to_go.front();
        possible_directions = get_possible_directions(position.m_position, map);

        // Check whether PacMan was found, if it wasn't, then add this field to the queue to be explored later
        for (const auto & direction : possible_directions) {
            CPosition exploring_position = position.m_position + direction;

            // If I explored this position before
            if (already_explored.find(exploring_position) != already_explored.end()) {
                continue;
            }

            if (exploring_position == pacman_position) {
                return starting_position + position.m_original_direction;    // Return, which way should the object move
            }

            already_explored.emplace(exploring_position);
            ways_to_go.emplace(exploring_position, position.m_original_direction);
        }

        ways_to_go.pop();
    }

    // It should never get here. If it does, Pacman is unreachable by the object and then just choose random direction
    return starting_position + choose_different_direction(EDirection::NONE, starting_position, map);
}
