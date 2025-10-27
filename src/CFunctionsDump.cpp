/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#include <fstream>
#include <sstream>
#include <iterator>
#include "CFunctionsDump.h"

using namespace std;


void CFunctionsDump::go_left(CPacMan & pacman) {
    pacman.change_direction(EDirection::LEFT);
}


void CFunctionsDump::go_right(CPacMan & pacman) {
    pacman.change_direction(EDirection::RIGHT);
}


void CFunctionsDump::go_up(CPacMan & pacman) {
    pacman.change_direction(EDirection::UP);
}


void CFunctionsDump::go_down(CPacMan & pacman) {
    pacman.change_direction(EDirection::DOWN);
}


void CFunctionsDump::quit(CApplication & application) {
    application.shut_down();
}


void CFunctionsDump::start_game(CApplication & application) {
    application.play();
}


void CFunctionsDump::help(const CInterface & interface) {
    interface.print_help();
}


void CFunctionsDump::print_appearances(const CInterface & interface) {
    interface.print_appearances();
}


void CFunctionsDump::print_commands(const CInterface & interface) {
    interface.print_commands();
}


void CFunctionsDump::load_appearances(const CInterface & interface, CObjectsAppearance & appearance) {
    CReadConfiguration::load_appearance(interface, appearance);
}


shared_ptr<CGame> CFunctionsDump::load_map(const CInterface & interface, const CObjectsAppearance & appearance,
                                           const CGameSettings & settings) {
    shared_ptr<CGame> game = CReadConfiguration::load_map(interface, appearance, settings);

    if (game == nullptr) {
        return nullptr;
    }

    interface.print_message("Load successful, but note, that executing this command overwrites all progress you made. "
                            "Do you want to continue? y/n\n");

    string answer = interface.read_line();
    while (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
        interface.print_message("Options: y-yes, n-no\n");
        answer = interface.read_line();
    }

    if (answer == "n" || answer == "N") {
        return nullptr;
    }

    interface.print_message("New game loaded!\n");

    return game;
}


shared_ptr<CGame> CFunctionsDump::load_settings(const CInterface & interface) {
    try {
        CGameSettings settings = CReadConfiguration::load_settings(interface);

        string answer;
        interface.print_message("\nNew settings loaded. However, if you want to start using it, a new game must be "
                                "generated. This action is irreversible and deletes any previous progress. "
                                "Do you want to continue? y/n\n");

        answer = interface.read_line();
        while (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
            interface.print_message("Options: y-yes, n-no\n");
            answer = interface.read_line();
        }

        if (answer == "n" || answer == "N") {
            return nullptr;
        }

        shared_ptr<CGame> new_game = make_shared<CGame>(CGame{});

        new_game->set_settings(settings);
        new_game->create_game();

        interface.print_message("Success. Everything is ready!\n");

        return new_game;

    } catch (const exception & e) {
        interface.print_message(std::string(e.what()) + "\n");
    }

    return nullptr;
}


void CFunctionsDump::initialize_default(CGame & game, CInterface & interface) {
    interface.print_message("Executing this command deletes all settings and overwrites all progress you made. "
                            "Do you want to continue? y/n\n");

    string answer = interface.read_line();
    while (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
        interface.print_message("Options: y-yes, n-no\n");
        answer = interface.read_line();
    }

    if (answer == "n" || answer == "N") {
        return;
    }

    CGameSettings new_settings{};
    game.set_settings(new_settings);
    game.create_game();
    interface.m_appearance.initialize_default();

    interface.print_message("Brand new...\n");
}


void CFunctionsDump::print_scoreboard(const CInterface & interface) {
    ifstream input_file("scoreboard");
    if (!input_file) {
        interface.print_message("Unfortunately, the scoreboard is not available.\n");
        return;
    }

    // I will use it to sort results immediately
    multimap<size_t, string, greater<>> results;
    while (!input_file.eof()) {
        string line;
        getline(input_file, line);

        CInterface::trim_line(line);

        // Somehow
        if (line.empty()) {
            continue;
        }

        vector<string> parts;
        istringstream iss(line);
        ostringstream oss;
        copy(istream_iterator<string>(iss), istream_iterator<string>(), back_inserter(parts));

        if (parts.size() < 2) {
            interface.print_message("Line in the file has invalid format (name or score is not present). "
                                    "Results are not available. The line:\n");
            interface.print_message(line + "\n");

            return;
        }

        // Check, if the last part (the score) is actually a number
        for (char letter : *(parts.end() - 1)) {
            if (!isdigit(letter)) {
                interface.print_message("Line in the file has invalid format (doesn't end with a score). "
                                        "Results are not available. The line:\n");
                interface.print_message(line + "\n");

                return;
            }
        }

        // The last one is score, so save and pop that
        size_t score = atoi((*(parts.end() - 1)).c_str());
        parts.pop_back();

        copy(parts.begin(), parts.end(), ostream_iterator<string>(oss, " "));
        results.emplace(score, oss.str());
    }

    if (results.empty()) {
        interface.print_message("The scoreboard is empty! Let's go and snatch some points!\n");
        return;
    }

    interface.print_message("The scoreboard:\n");
    int counter = 1;
    for (auto itr = results.begin(); itr != results.end() && counter < 11; itr++) {
        interface.print_message(to_string(counter) + ". " + itr->second + " " + to_string(itr->first) + "\n");
        counter++;
    }
}


void CFunctionsDump::print_settings(const CInterface & interface, const CGameSettings & settings) {
    settings.print(interface.m_os);
}
