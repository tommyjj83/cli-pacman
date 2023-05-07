/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#ifndef SEMESTRAL_CREADCONFIGURATION_H
#define SEMESTRAL_CREADCONFIGURATION_H

#include "CInterface.h"
#include "CObjectsAppearance.h"
#include <map>

/**
 * This class takes care of loading the configuration files
 */
class CReadConfiguration {
  public:
    CReadConfiguration() = default;

    /**
     * This method handles the configuration of the application, such as the commands or characters appearance.
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[in, out] appearance CObjectAppearance object, this method may change appearance of some objects
     */
    void load_configuration(const CInterface & interface, CObjectsAppearance & appearance) const;


    /**
     * This method handles reading a predefined map by user in map_config.txt
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[in] appearance CAppearance object, using which the application will recognize objects
     * @returns New map loaded from the file
     */
    CMap load_map(const CInterface & interface, const CObjectsAppearance & appearance) const;


    /**
     * This method handles reading a predefined object appearance by user in appearance_config.txt
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[out] appearance CAppearance object, using which the application will recognize objects
     */
     void load_appearance(const CInterface & interface, CObjectsAppearance & appearance) const;
};


#endif //SEMESTRAL_CREADCONFIGURATION_H
