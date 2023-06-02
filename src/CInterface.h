/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "CCommandKeys.h"
#include "CGameSettings.h"
#include "CObjectsAppearance.h"


/**
 * This class takes care of communication with user. Handles IO actions.
 */
class CInterface {
  public:
    CInterface(std::istream & is, std::ostream & os)
    :   m_is{is},
        m_os{os} {
        m_appearance.initialize_default();
        m_command_keys.initialize_default();
    }

    CInterface(const CInterface & other) = default;

    CInterface & operator= (const CInterface & other) = delete;

    ~CInterface() = default;

    /**
     * Shows help options of the game
     */
    void print_help() const;

    /**
     * Shows default prompt message
     */
    void print_prompt_message() const;

    /**
     * Prints out a given message.
     * @param[in] message Message to be printed
     */
    void print_message(const std::string & message) const;

    /**
     * Parses an input from the user, so that every command is separated. Checks if the command is available
     * @param[in] game_is_on If the game is running or not yet
     * @returns Returns vector of names of commands
     */
    [[nodiscard]] std::vector<std::string> get_commands(bool game_is_on) const;

    /**
     * Loads a line from the input stream. Leading and ending whitespaces are deleted
     * @throws std::runtime_error If end of file was reached in the input stream
     * @returns A string read from the input stream
     */
    [[nodiscard]] std::string read_line() const;

    /**
     * Prints out appearances of all objects.
     */
    void print_appearances() const;

    /**
     * Prints out commands and its keys
     */
    void print_commands() const;

    /**
     * This method trims initial and ending whitespaces
     * @param[in, out] line Line to be trimmed, trimmed line is returned in this variable
     */
    static void trim_line(std::string & line);

    /** @var Input stream */
    std::istream & m_is;
    /** @var Output stream */
    std::ostream & m_os;
    /** @var Stores appearance of objects */
    CObjectsAppearance m_appearance{};

  private:
    /** @var Stores keys of each command */
    CCommandKeys m_command_keys{};

    /**
     * Method parses line with commands
     * @param[in] line String to be parsed
     * @returns A vector of commands keys, that were separated by ','
     */
    [[nodiscard]] std::vector<char> parse_line(const std::string & line) const ;
};
