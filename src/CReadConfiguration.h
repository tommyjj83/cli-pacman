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
     * This method takes care of the configuration of the application, such as the commands or characters appearance.
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[in, out] appearance CObjectAppearance object, this method may change appearance of some objects
     */
    void load_configuration(const CInterface & interface, CObjectsAppearance & appearance) const;
};


#endif //SEMESTRAL_CREADCONFIGURATION_H
