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
     * @param[in] command Command, which key should be changed
     * @param[in] new_key Value (character), which should be used as @commands key
     * @returns Returns true, if change was successful, false otherwise
     */
    bool change_key(const std::string & command, char new_key);

    /**
     * Searches and returns key of given command
     * @param[in] command Command which key should be determined
     * @throw std::invalid_argument If key of given command is not found
     * @returns Character representing given command
     * */
    [[nodiscard]] char get_key(const std::string & object) const;

  private:
    /** @var Map storing characters, that represent objects appearance */
    std::map<std::string, char> m_keys;
};

