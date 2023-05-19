/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/1/23
 */

#pragma once

#include <vector>
#include <memory>
#include "CField.h"
#include "CPosition.h"

/**
 * Class representing a map, on which the game happens
 */
class CMap {
  public:
    CMap() = default;

    /**
     * Constructor pre-initializes a map of given dimensions
     * @param[in] height Height of the map
     * @param[in] width Width of the map
     */
    CMap(size_t height, size_t width)
    :   m_fields{} {
        m_fields.resize(height);

        for (auto & row : m_fields) {
            row.resize(width);
        }
    }

    CMap(const CMap & other) {
        m_fields.resize(other.m_fields.size());
        for (auto & row : m_fields) {
            row.resize(other.m_fields[0].size());
        }

        for (size_t row = 0; row < other.m_fields.size(); row++) {
            for (size_t column = 0; column < other.m_fields[row].size(); column++) {
                m_fields[row][column] = std::make_shared<CField>(*other.m_fields[row][column]);
            }
        }
    };

    CMap & operator= (CMap other) {
        std::swap(m_fields, other.m_fields);
    };

    ~CMap() = default;

    /**
     * Method used to build the map according to given parameters
     * @param[in] width Width of the new map
     * @param[in] height Height of the new map
     * @param[in] number_of_walls Number of walls. Surrounding walls should not be contained it the number
     * @returns Returns true, if build was successful, false otherwise
     */
    bool build_map(size_t width, size_t height, size_t number_of_walls);

    /**
     * Checks if given position is accessible (is on the map and field on the given position is not a wall)
     * @param[in] position Position to be checked
     * @returns Returns true, if position is valid (is on the map and field on the given position is not a wall),
     *      false otherwise
     */
    [[nodiscard]] bool position_is_valid(const CPosition & position) const;

    /**
     * This method returns field on given coordinates
     * @param[in] position Position of desired field
     * @throws std::out_of_range if indexes are not on the map
     * @returns Field located on given coordinates
     */
    [[nodiscard]] CField & get_field(const CPosition & position) const;

    /**
     * Places given field on the map on the position specified. Checks the validity of the position
     * @param[in] position Position, on which the field should be placed
     * @param[in] field_to_add Shared pointer on a filed to be added
     * @returns True, if the position was on the map, so it was added, false otherwise
     */
    bool set_field(const CPosition & position, std::shared_ptr<CField> field_to_add);

    /**
     * Prints out the map
     * @param[out] os Output stream to use for output
     * @param[in] appearance CObjectsAppearance object used to determine appearance of each field
     */
    void print(std::ostream & os, const CObjectsAppearance & appearance) const;

    /**
     * Chooses a random valid position on the map of the object given. Does all necessary actions, so everything will
     *      be in valid state after this method is done
     * @param[out] object Shared pointer to an object to be placed randomly on the map
     * @returns True, if placement was successful, false otherwise
     */
    bool set_random_valid_position(std::shared_ptr<CDynamicObject> & object) const;

    /**
     * Updates all static items on the map
     */
    void update_static_items() const;

  private:
    /** @var Stores fields of the map, position on the map corresponds with the indexes in this container */
    std::vector<std::vector<std::shared_ptr<CField>>> m_fields;
};
