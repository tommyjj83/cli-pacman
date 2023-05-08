/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#pragma once

#include <map>
#include <string>

/**
 * Class storing information about how does each object look like
 */
class CObjectsAppearance {
  public:
    CObjectsAppearance() = default;

    /**
     * Initializes objects appearance with default values, all previous configuration will be overwritten
     */
    void initialize_default();

    /**
     * Changes given object appearance
     * @param[in] object Object, which appearance should be changed
     * @param[in] new_value Value (character), which should be used as @object appearance
     * @returns Returns true, if change was successful, false otherwise
     */
    bool change_appearance(const std::string & object, char new_value);

    /**
     * Searches and returns appearance of given object
     * @param[in] object Object which appearance should be determined
     * @throw std::invalid_argument if appearance of given object is not found
     * @returns Character representing given objects appearance
     */
    [[nodiscard]] char get_appearance(const std::string & object) const;

  private:
    /** @var Map storing characters, that represent objects appearance */
    std::map<std::string, char> m_appearances;
};
