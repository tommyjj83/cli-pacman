/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/14/23
 */

#include <queue>
#include <set>
#include "CRunAway.h"

using namespace std;

CPosition CRunAway::move(const CPosition & starting_position, const EDirection & current_direction,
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
            return starting_position + choose_different_direction(direction, starting_position, map);
        }

        // Here the position cannot be already explored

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
                return starting_position + choose_different_direction(position.m_original_direction, starting_position,
                                                                      map);    // Returns the way the object should move
            }

            already_explored.emplace(exploring_position);
            ways_to_go.emplace( exploring_position, position.m_original_direction);
        }

        ways_to_go.pop();
    }
}


EDirection CRunAway::choose_different_direction(const EDirection & unwanted_direction, const CPosition & current_position,
                                                const CMap & map) {
    vector<EDirection> possible_directions = get_possible_directions(current_position, map);

    if (possible_directions.empty()
        || (possible_directions.size() == 1 && possible_directions[0] == unwanted_direction)) {
        return EDirection::NONE;
    }

    // Should not run into a cycle thanks to the condition above
    while (true) {
        EDirection possible_direction = possible_directions[rand() % possible_directions.size()];

        if (possible_direction == unwanted_direction) {
            continue;
        }

        return possible_direction;
    }
}
