/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#pragma once

#include <functional>
#include <memory>
#include <string>
#include "CApplication.h"

/**
 * Class representing one command
 */
class CCommand {
  public:
    CCommand(std::string name, std::string description,
             const std::function<void (std::unique_ptr<CGame> & game, std::unique_ptr<CInterface> & interface)> & function)
    :   m_function{function},
        m_name{std::move(name)},
        m_description{std::move(description)} {};

    /**
     * Method, that executes the command
     * @param[in, out] game The game, where to perform the command
     * @param[in, out] interface Interface used to communicate with the player
     */
    void Execute(std::unique_ptr<CGame> & game, std::unique_ptr<CInterface> & interface);

    /**
     * Name of the command getter
     * @returns Name of the command
     */
    [[nodiscard]] std::string get_name() const;

  private:
    /** @var Function of this command */
    std::function<void (std::unique_ptr<CGame> & game, std::unique_ptr<CInterface> & interface)> m_function;
    /** @var Name of the command */
    std::string m_name;
    /** @var Description of function of the command */
    std::string m_description;
};
