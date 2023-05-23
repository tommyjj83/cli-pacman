/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#include <fstream>
#include <sstream>
#include <iterator>
#include "CFunctionsDump.h"

using namespace std;


void CFunctionsDump::go_left(const CGame & game) {
    game.m_pacman->change_direction(EDirection::LEFT);
}


void CFunctionsDump::go_right(const CGame & game) {
    game.m_pacman->change_direction(EDirection::RIGHT);
}


void CFunctionsDump::go_up(const CGame & game) {
    game.m_pacman->change_direction(EDirection::UP);
}


void CFunctionsDump::go_down(const CGame & game) {
    game.m_pacman->change_direction(EDirection::DOWN);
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
    return CReadConfiguration::load_map(interface, appearance, settings);
}


shared_ptr<CGame> CFunctionsDump::load_settings(const CInterface & interface) {
    try {
        CGameSettings settings = CReadConfiguration::load_settings(interface);

        string answer;
        interface.print_message("Nastavení načteno. Pokud ho však chcete začít používat, musí se "
                                "vygenerovat nová hra. Tato akce je nevratná a smaže jakýkoli dosavadní postup."
                                "Chcete pokračovat? y/n");

        answer = interface.read_line();
        while (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
            interface.print_message("Možnosti: y-ano, n-ne");
            answer = interface.read_line();
        }

        if (answer == "n" || answer == "N") {
            return nullptr;
        }

        shared_ptr<CGame> new_game = make_shared<CGame>(CGame{});

        new_game->set_settings(settings);
        new_game->create_game();

        return new_game;

    } catch (const exception & e) {
        interface.print_message(e.what());
    }

    return nullptr;
}


void CFunctionsDump::initialize_default(CGame & game, CInterface & interface) {
    interface.print_message("Provední tohoto příkazu smaže všechno nastavení a přepíše dosavadní postup. Chcete"
                            " pokračovat? y-ano, n-ne");

    string answer = interface.read_line();
    while (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
        interface.print_message("Možnosti: y-ano, n-ne");
        answer = interface.read_line();
    }

    if (answer == "n" || answer == "N") {
        return;
    }

    CGameSettings new_settings{};
    game.set_settings(new_settings);
    game.create_game();
    interface.m_appearance.initialize_default();
}


void CFunctionsDump::print_scoreboard(const CInterface & interface) {
    ifstream input_file("scoreboard.txt");
    if (!input_file) {
        interface.print_message("Bohužel výsledková listina nejlepších není k dispozici.");
        return;
    }

    // I will use it to sort results immediately
    multimap<size_t, string, greater<>> results;
    while (!input_file.eof()) {
        string line;
        getline(input_file, line);

        // Somehow
        if (line.empty()) {
            continue;
        }

        vector<string> parts;
        istringstream iss(line);
        ostringstream oss;
        copy(istream_iterator<string>(iss), istream_iterator<string>(), back_inserter(parts));

        if (parts.size() < 2) {
            interface.print_message("Řádek v souboru má nesprávný formát (jméno nebo skóre není přítomné)."
                                    " Výsledky jsou nedostupné.");
            return;
        }

        // Check, if the last part (the score) is actually a number
        for (char letter : *(parts.end() - 1)) {
            if (!isdigit(letter)) {
                interface.print_message("Řádek v souboru má nesprávný formát (nekončí celkovým skóre). "
                                        "Výsledky jsou nedostupné.");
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
        interface.print_message("Výsledková listina je prázná! Tak šup nažeň nějaké body.");
        return;
    }

    interface.print_message("Výsledková listina:");
    int counter = 1;
    for (auto itr = results.begin(); itr != results.end() && counter < 11; itr++) {
        interface.print_message(to_string(counter) + ". " + itr->second + "\t" + to_string(itr->first));
        counter++;
    }
}
