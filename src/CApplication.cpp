/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#include "CApplication.h"
#include <string>

using namespace std;

void CApplication::run() {
    interface.print_map(m_game->get_map(), m_appearance);
    interface.print_prompt_message();

    std::vector<string> user_commands = interface.get_input();

    // TODO commands

    m_game->update();
}
