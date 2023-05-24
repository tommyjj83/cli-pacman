/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/8/23
 */

#pragma once

#include <map>
#include <string>

class CCommandKeys {
  public:
    CCommandKeys() = default;

    /**
     * Initializes commands keys with default values, all previous configuration will be overwritten
     */
    void initialize_default();

    /**
     * Changes key of given command
     *      Command comparison is case insensitive.
     * @param[in] command Command, which key should be changed
     * @param[in] new_key Value (character), which should be used as commands key
     * @throws std::invalid_argument if an error when assigning occurred
     * @returns Returns true, if change was successful, false otherwise
     */
    [[maybe_unused]] bool change_key(const std::string & command, char new_key);

    /**
     * Searches and returns key of given command
     *      Command comparison is case insensitive.
     * @param[in] command Command which key should be determined
     * @returns Character representing given command. If the key was not found, returns \0 (terminating null)
     * */
    [[nodiscard]] char get_key(const std::string & command) const;

    /**
     * Searches and returns command of given key.
     *      Key comparison is case insensitive.
     * @param[in] key Key which command should be determined
     * @returns Name of the command invoked by given key. If the command was not found, returns empty string
     * */
    [[nodiscard]] std::string get_command(char key) const;

    /**
     * Provides read-only iterator to the beginning of the map of the keys
     * @returns Read-only iterator to the beginning of the map of the keys
     */
    [[nodiscard]] std::map<std::string, char>::const_iterator begin() const;

    /**
     * Provides read_only iterator to behind the end of the keys map
     * @returns Read-only iterator to behind the end of the keys map
     */
    [[nodiscard]] std::map<std::string, char>::const_iterator end() const;

    /**
     * Determines, whether the command is possible to be executed in current application state.
     *      Command comparison is case insensitive.
     * @param[in] command Name of the command which availability should be determined
     * @param[in] game_is_on States, whether the game is running, or it is down (so only application is running)
     * @returns True, if the command is available in given application state, false otherwise
     *      Note, that if the command is not found, function will return false
     */
    [[nodiscard]] bool command_is_available(const std::string & command, bool game_is_on) const;

  private:
    /** @var Map storing commands and its corresponding keys */
    std::map<std::string, char> m_keys;
    /** @var Map storing keys and its corresponding commands */
    std::map<char, std::string> m_commands;
    /** @var Map storing availability of commands during run of the application
     *      First element of the pair is the command name, second is a pair of two bool flags, where first indicates,
     *      whether it is allowed in the application mode, second if it is allowed in the game mode
     */
    std::map<std::string, std::pair<bool, bool>> m_command_availability;
};

