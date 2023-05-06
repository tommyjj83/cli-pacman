/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#ifndef SEMESTRAL_CMAP_H
#define SEMESTRAL_CMAP_H

#include "CField.h"
#include "CPosition.h"
#include <vector>

/**
 * Class representing a map, on which the game happens
 */
class CMap {
  public:
    CMap() = default;
    CMap(const CMap & other) = default;
    CMap & operator= (const CMap & other) = delete;
    ~CMap() = default;

    /**
     * Method used to build the map according to given parameters
     * @param width Width of the new map
     * @param height Height of the new map
     * @param number_of_walls Number of walls. Surrounding walls should not be contained it the number
     * @returns Returns true, if build was successful, false otherwise
     */
    bool build_map(size_t width, size_t height, size_t number_of_walls);

    /**
     * Checks if given position is accessible (is on the map and field on the given position is not a wall)
     * @param position Position to be checked
     * @returns Returns true, if position is valid, false otherwise
     */
    bool position_is_valid(const CPosition & position) const;

  private:
    /** @var Stores fields of the map, position on the map corresponds with the indexes in this container */
    std::vector<std::vector<CField>> m_fields;
};


#endif //SEMESTRAL_CMAP_H
