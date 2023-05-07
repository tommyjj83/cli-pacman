/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#ifndef SEMESTRAL_CINTERFACE_H
#define SEMESTRAL_CINTERFACE_H

#include <ostream>
#include <istream>
#include <vector>
#include <string>
#include "CGame.h"

/**
 * This class takes care of communication with user. Handles IO actions.
 */
class CInterface {
  public:
    CInterface(std::istream & is, std::ostream & os)
    :   m_is{is},
        m_os{os} {}


    /**
     * Shows help options of the game
     */
    void print_help() const;

    /**
     * Prints status of the game
     * @param game Game, which status should be printed
     */
    void print_game_state(const CGame & game) const;

    /**
     * Prints out given map
     * @param map Map to be printed
     */
    void print_map(const CMap & map, const CObjectsAppearance & appearance) const;

    /**
     * Shows default prompt message
     */
    void print_prompt_message() const;

    /**
     * Prints out a given message.
     * @param message Message to be printed
     */
    void print_message(const std::string & message) const;

    /**
     * Parses an input from the user, so that every command is separated
     * @returns Returns vector of parsed commands
     */
    std::vector<std::string> get_input() const;

  private:
    /** @var Input stream */
    std::istream & m_is;
    /** @var Output stream */
    std::ostream & m_os;
};


#endif //SEMESTRAL_CINTERFACE_H
