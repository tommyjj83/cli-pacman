/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include <string>
#include "CApplication.h"

using namespace std;

void CApplication::run() {
    m_interface->print_map(m_game->get_map());
    m_interface->print_prompt_message();

    std::vector<string> user_commands = m_interface->get_input();

    // TODO commands

    m_game->update();

    if (!m_is_running) {
        return;
    }
}


void CApplication::shut_down() {
    m_is_running = false;
}


bool CApplication::add_command(const CCommand & command) {
    return m_commands.emplace(command.get_name(), command).second;
}
