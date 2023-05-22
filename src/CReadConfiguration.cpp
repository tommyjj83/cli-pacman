/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include <fstream>
#include <sstream>
#include "CCherry.h"
#include "CCoin.h"
#include "CGhost.h"
#include "CPacMan.h"
#include "CTeleport.h"
#include "CReadConfiguration.h"
#include "CGoStraight.h"

using namespace std;

void CReadConfiguration::load_appearance(const CInterface & interface, CObjectsAppearance & appearance) {
    ifstream input_file("appearance_config.txt", ios::in);

    if (!input_file) {
        interface.print_message("No file \'appearance_config.txt\' found.");
        return;
    }

    string line;
    while (!input_file.eof()) {
        getline(input_file, line);
        trim_line(line);
        if (line.empty()) {
            continue;
        }

        pair<string, char> new_appearance;
        // If parsing fails, continue reading.
        try {
            new_appearance = parse_line(line);
        } catch (const exception & e) {
            interface.print_message(e.what());
            continue;
        }

        // See CObjectsAppearance.change_appearance
        try {
            appearance.change_appearance(new_appearance.first, new_appearance.second);
        } catch (const exception & e) {
            interface.print_message(e.what());
            continue;
        }

        interface.print_message("OK: " + new_appearance.first + '\'' + new_appearance.second + '\'');
    }

    interface.print_message("Read successful. New appearance:\n");
    interface.print_appearances();
}


CGame CReadConfiguration::load_map(const CInterface & interface, const CObjectsAppearance & appearance,
                                   const CGameSettings & settings) {
    vector<string> lines;

    try {
        lines = read_map_file("map_config.txt");
    } catch (const exception & e) {
        interface.print_message("No file \'map_config.txt\' found.");
        throw logic_error("Error while opening the file");
    }

    try {
        return create_game(appearance, lines, settings);
    } catch (const exception & e) {
        interface.print_message(e.what());
        throw logic_error("Error while creating a game");
    }
}


CGameSettings CReadConfiguration::load_settings(const CInterface & interface) {
    ifstream input_file("game_settings_config.txt", ios::in);

    if (!input_file) {
        interface.print_message("No file \'game_settings_config.txt\' found.");
        throw logic_error("Error while opening the file");
    }

    string line, to_set, left_over;
    double value;
    CGameSettings new_settings{};   // Default initialized

    while (!input_file.eof()) {
        getline(input_file, line);
        trim_line(line);
        if (line.empty()) {
            continue;
        }

        istringstream iss{line};

        iss >> to_set >> value >> left_over;

        if (left_over.empty()) {
            left_over.clear();
            interface.print_message("Invalid character at the end of the line. Format: TO_SET VALUE");
            continue;
        }

        if (to_set == "GHOST_SPEED") {
            if (value > 5 || value < 1) {
                interface.print_message("Speed values has to be between 1 and 5");
                continue;
            }
            new_settings.ghost_speed = value;
        } else if (to_set == "VULNERABLE_GHOST_SPEED") {
            if (value > 5 || value < 1) {
                interface.print_message("Speed values has to be between 1 and 5");
                continue;
            }
            new_settings.vulnerable_ghost_speed = value;
        } else if (to_set == "PACMAN_SPEED") {
            if (value > 5 || value < 1) {
                interface.print_message("Speed values has to be between 1 and 5");
                continue;
            }
            new_settings.pacman_speed = value;
        } else if (to_set == "HUNTING_PACMAN_SPEED") {
            if (value > 5 || value < 1) {
                interface.print_message("Speed values has to be between 1 and 5");
                continue;
            }
            new_settings.hunting_pacman_speed = value;
        } else if (to_set == "HUNTING_TIME") {
            if (value < 1) {
                interface.print_message("Hunting time has to be at least 1");
                continue;
            }
            new_settings.hunting_time = value;
        } else if (to_set == "OBJECTS_TTL") {
            if (value < 1) {
                interface.print_message("Objects time to live has to be at least 1");
                continue;
            }
            new_settings.objects_ttl = value;
        } else if (to_set == "MAP_WIDTH") {
            if (value < 10 || value > 80) {
                interface.print_message("Map width has to be between 10 and 80.");
                continue;
            }
            new_settings.map_width = value;
        } else if (to_set == "MAP_HEIGHT") {
            if (value < 10 || value > 80) {
                interface.print_message("Map height has to be between 10 and 80.");
                continue;
            }
            new_settings.map_height = value;
        } else {
            interface.print_message("Settings not found");
        }
    }

    interface.print_message("Read successful. New settings:\n");
    interface.print_settings(new_settings);

    return new_settings;
}


void CReadConfiguration::trim_line(std::string & line) {
    size_t first_letter = line.find_first_not_of(" \t\n");
    if (first_letter == string::npos) {
        line = "";
        return;
    }

    size_t last_letter = line.find_last_not_of(" \t\n");

    line = line.substr(first_letter, last_letter - first_letter + 1);
}


pair<string, char> CReadConfiguration::parse_line(const string & line) {
    string object;
    char object_appearance;
    char buffer[3]; // [0] '    [1] '   [2] *empty*

    istringstream iss{line};
    iss >> object >> buffer[0];

    if (buffer[0] != '\'' || iss.eof()) {
        throw std::invalid_argument("Incorrect format. Format: PACMAN '#'\tHINT: Appearance must be inside \'\'");
    }

    object_appearance = iss.get();

    if (object_appearance == '\n' || object_appearance == '\t') {
        throw std::invalid_argument("Newline and tab is not allowed as an objects appearance.");
    }

    if (iss.eof()) {
        throw std::invalid_argument("Incorrect format. Format (example): PACMAN '#'\tHINT: Missing appearance");
    }

    buffer[1] = iss.get();

    if (buffer[1] != '\'') {
        throw std::invalid_argument("Incorrect format. Format: PACMAN '#'.\tHINT: Missing ending \'");
    }

    iss >> buffer[2];

    if (!iss.eof()) {
        throw std::invalid_argument("Incorrect format. Format: PACMAN '#'\t"
                                    "HINT: Unexpected character at the end of the line.");
    }

    return make_pair(object, object_appearance);
}


std::vector<std::string> CReadConfiguration::read_map_file(const std::string & infile) {
    ifstream input_file(infile, ios::in);

    if (!input_file) {
        throw std::logic_error("No file map_config.txt found.");
    }

    vector<string> lines;
    for (string line; getline(input_file, line);) {
        trim_line(line);
        if (line.length() == 0) {
            continue;
        }

        lines.emplace_back(line);
    }

    return lines;
}


void CReadConfiguration::validate_map_size(const std::vector<std::string> & map) {
    if (map.empty()) {
        throw logic_error("Invalid height of map. Minimum size is 5x5.");
    }

    // Surely there is one, and all of them needs to have the same height, so even the first one
    size_t ref_len = map[0].length();

    for (const auto & line: map) {
        if (line.length() != ref_len) {
            throw logic_error("Inconsistent size of map. All rows need to have same amount of characters");
        }
    }

    if (ref_len < 5) {
        throw logic_error("Invalid width of map.");
    }
}


bool CReadConfiguration::is_surrounded_by_walls(char wall, const vector<string> & map) {
    for (const char character : map[0]) {
        if (character != wall) {
            return false;
        }
    }

    for (const char character : map[map.size() - 1]) {
        if (character != wall) {
            return false;
        }
    }

    for (const string & line : map) {
        if (line[0] != wall || line[map[0].length()] != wall) {
            return false;
        }
    }

    return true;
}


shared_ptr<CField> CReadConfiguration::create_field(const string & object, size_t x, size_t y,
                                                    const CGameSettings & settings, CGame & new_game) {
    shared_ptr<CField> new_field = make_shared<CField>(CField{});
    new_field->set_accessibility(true);  // All fields, except the wall, are accessible


    if (object == "CHERRY") {
        new_field->add_static_object(CCherry{settings.objects_ttl});

    } else if (object == "COIN") {
        // Coin needs to stay as long as possible
        new_field->add_static_object(CCoin{numeric_limits<size_t>::max()});
        new_game.increase_number_of_coins();

    } else if (object == "EMPTY_FIELD") {
        // Do nothing

    } else if (object == "GHOST" || object == "VULNERABLE_GHOST"){
        shared_ptr<CMove> move = CMove::choose_random_moving_mode();
        CGhost new_object{1, *move, settings.ghost_speed};
        new_object.set_position(CPosition{x, y}, new_field);
        new_field->m_has_someone_on = true;

        new_game.add_ghost(make_shared<CGhost>(new_object));

    } else if (object == "PACMAN") {
        if (new_game.m_pacman != nullptr) {
            throw logic_error("Only one pacman is allowed.");
        }

        CPacMan new_object{3, settings.pacman_speed};
        new_object.set_position(CPosition{x, y}, new_field);
        new_field->m_has_someone_on = true;
        new_game.m_pacman = make_shared<CPacMan>(new_object);

    } else if (object == "WALL") {
        new_field->set_accessibility(false);

    }

    return new_field;
}


bool CReadConfiguration::handle_teleports(const std::vector<std::string> & string_map, CMap & map,
                                          char teleport_appearance) {
    bool was_first = false;
    CPosition position_of_first{};
    CField new_field{};
    new_field.set_accessibility(true);  // Fields with teleports are always accessible

    for (size_t x = 0; x < string_map.size(); x++) {
        for (size_t y = 0; y < string_map[0].length(); y++) {
            if (string_map[x][y] != teleport_appearance) {
                continue;
            }

            // I have a teleport
            if (!was_first) {
                position_of_first.m_x = x;
                position_of_first.m_y = y;
                was_first = true;
                continue;
            }

            // I have two teleports to join, so new fields are created
            new_field.add_static_object(CTeleport{position_of_first, CPosition{x, y}, 5});
            map.set_field(position_of_first, make_shared<CField>(new_field));
            // This basically changes the static object to a new one (other side of the teleport
            new_field.add_static_object(CTeleport{CPosition{x, y}, position_of_first, 5});
            map.set_field(CPosition{x, y}, make_shared<CField>(new_field));

            was_first = false;
        }
    }

    // If was_first == true, then there was odd number of teleports and false should be returned
    return !was_first;
}


CGame CReadConfiguration::create_game(const CObjectsAppearance & appearance,
                                      const std::vector<std::string> & map, const CGameSettings & settings) {
    validate_map_size(map);

    char wall_character = appearance.get_appearance("WALL");

    if (!is_surrounded_by_walls(wall_character, map)) {
        throw logic_error("Map must be surrounded by walls from all sides.");
    }

    // Teleport needs a special treatment. It's validation and creation is more complicated than other objects, so it's
    // done separately
    char teleport_appearance = appearance.get_appearance("TELEPORT");
    CMap new_map{map.size(), map[0].length()};
    CGame new_game{};

    // Handles teleports separately. It is because they need to be pared, unlike other objects
    if (handle_teleports(map, new_map, teleport_appearance) == false) {
        throw logic_error("Invalid number of teleports. Number of teleports needs to be even.");
    }

    for (size_t x = 0; x < map.size(); x++) {
        for (size_t y = 0; y < map[0].length(); y++) {
            // Teleports were handled above
            if (map[x][y] == teleport_appearance) {
                continue;
            }

            // Finds out, which object should be added next
            string object;
            try {
                object = appearance.get_object(map[x][y]);
            } catch (const exception & e) {
                throw logic_error("Object with given appearance not found.");
            }

            // Creates a new field and adds it to the map
            // Here the error will be ignored, so it can be handled outside
            shared_ptr<CField> new_field = create_field(object, x, y, settings, new_game);
            new_map.set_field(CPosition{x, y}, new_field);
        }
    }

    if (!new_game.there_is_a_coin()) {
        throw logic_error("There is no coin on the map!");
    }

    new_game.set_settings(settings);

    return new_game;
}
