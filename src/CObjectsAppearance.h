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
     * Changes given objects appearance. Doesn't allow change, if two objects would have the same appearance
     * @param[in] object Object, which appearance should be changed
     * @param[in] new_value Value (character), which should be used as @object appearance
     * @throws std::invalid_argument if object doesn't exist or two objects would have the same appearance
     */
    void change_appearance(const std::string & object, char new_value);

    /**
     * Searches and returns appearance of given object, or \0 if the object was not found
     * @param[in] object Object which appearance should be determined
     * @returns Character representing given objects appearance, or \0 if the object was not found
     */
    [[nodiscard]] char get_appearance(const std::string & object) const;

    /**
     * Searches, which object does have desired appearance
     * @param[in] appearance Character, representing the unknown object
     * @throw std::invalid_argument if given object is not found
     * @returns The object with given appearance
     */
    [[nodiscard]] const std::string & get_object(char appearance) const;

    [[nodiscard]] std::map<std::string, char>::const_iterator begin() const;

    [[nodiscard]] std::map<std::string, char>::const_iterator end() const;

  private:
    /** @var Map storing characters, that represent objects appearance */
    std::map<std::string, char> m_appearances;
    /** @var Map storing characters, that represent objects appearance */
    std::map<char, std::string> m_objects;
};
