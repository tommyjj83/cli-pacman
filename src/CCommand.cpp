/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#include "CCommand.h"

void CCommand::Execute(std::unique_ptr<CGame> & game, std::unique_ptr<CInterface> & interface) {
    m_function(game, interface);
}


std::string CCommand::get_name() const {
    return m_name;
}
