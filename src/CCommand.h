/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#ifndef SEMESTRAL_CCOMMAND_H
#define SEMESTRAL_CCOMMAND_H

#include <functional>
#include "CApplication.h"

/**
 * Class representing one command
 */
class CCommand {
  public:
    CCommand(const std::function<void (const CApplication & application)> & function, char key)
    :   m_function{function},
        key{key} {};

    /**
     * Method that will execute the command
     * @param[out] application Application above which the command will be executed
     */
    void Execute(const CApplication & application);

  private:
    /** @var Function of this command */
    std::function<void (const CApplication & application)> m_function;
    /** @var Character, that triggers this command */
    char key;
};


#endif //SEMESTRAL_CCOMMAND_H
