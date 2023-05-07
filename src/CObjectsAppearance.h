/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#ifndef SEMESTRAL_COBJECTSAPPEARANCE_H
#define SEMESTRAL_COBJECTSAPPEARANCE_H

#include "EObjects.h"
#include <map>

/**
 * Class storing information about how does each object look like
 */
class CObjectsAppearance {
  public:
    CObjectsAppearance() = default;

    /**
     * Loads the map with the appearance with default values
     */
    void initialize();

    /**
     * Changes given object appearance
     * @param object Object, which appearance should be changed
     * @param new_value Value (character), which should be used as @object appearance
     * @returns Returns true, if change was successful, false otherwise
     */
    bool change(EObjects object, char new_value);

    /**
     * Searches and returns appearance of given object
     * @param object Object which appearance should be determined
     * @returns Character representing given objects appearance
     */
    char get_appearance(EObjects object) const;

  private:
    /** @var Map storing characters, that represent objects appearance */
    std::map<EObjects, char> m_characters;
};


#endif //SEMESTRAL_COBJECTSAPPEARANCE_H
