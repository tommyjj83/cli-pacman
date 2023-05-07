/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include "CReadConfiguration.h"
#include <fstream>

using namespace std;

void CReadConfiguration::load_configuration(const CInterface & interface, CObjectsAppearance & appearance) const {}


CMap CReadConfiguration::load_map(const CInterface & interface, const CObjectsAppearance & appearance) const {
    ifstream input_file("map_config.txt", ios::in);

    if (!input_file) {
        throw std::logic_error("No file map_config.txt found.");
    }

    vector<string> lines;
    for (string line; getline(input_file, line);) {
        if (line.length() == 0) {
            continue;
        }

        lines.emplace_back(line);
    }

    if (lines.size() < 0) {
        throw logic_error("Invalid height of map error.");
    }

    size_t ref_len = lines[0].length();

    for (const auto & line: lines) {
        // TODO trim
        if (line.length() != ref_len) {
            throw logic_error("Inconsistent size of map error.");
        }
    }

    if (ref_len < 5) {
        throw logic_error("Invalid width of map error.");
    }

    // TODO create map
    CMap new_map = CMap{};

}
