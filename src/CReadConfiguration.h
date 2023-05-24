/**
 * @author Tomáš Jaroš, <jarosto4@fit.cvut.cz>
 * @date 5/6/23
 */

#pragma once

#include <map>
#include <string>
#include "CInterface.h"
#include "CObjectsAppearance.h"
#include "CGame.h"

/**
 * This class takes care of loading the configuration files
 */
class CReadConfiguration {
  public:
    CReadConfiguration() = default;

    /**
     * This method handles reading a predefined map by user in map_config.txt
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[in] appearance CAppearance object, using which the application will recognize objects
     * @param[in] settings CGameSettings object representing game settings
     * @returns New game corresponding to the map provided with the settings given or nullptr if an error occurred
     */
    [[nodiscard]] static std::shared_ptr<CGame> load_map(const CInterface & interface,
                                                         const CObjectsAppearance & appearance,
                                                         const CGameSettings & settings);

    /**
     * This method handles reading a predefined object appearance by user in appearance_config.txt
     * @param[in] interface CInterface object using which the method can interact with the user
     * @param[out] appearance CAppearance object, using which the application will recognize objects
     */
     static void load_appearance(const CInterface & interface, CObjectsAppearance & appearance);

     /**
      * This method handles reading a settings of a game from game_settings_config.txt
      * @param[in] interface Interface used for communication with the user
      * @throws std::logic_error If the file game_settings_config.txt does not exist
      * @returns CGameSettings object storing the settings set by a user
      */
     static CGameSettings load_settings(const CInterface & interface);

  private:
    /**
     * This method trims initial and ending whitespaces
     * @param[in, out] line Line to be trimmed, trimmed line is returned in this variable
     */
    static void trim_line(std::string & line);

    /**
     * This method reads the map (characters) from the infile. Does not check, if the map is valid. Returns without
     *      initial and ending whitespaces
     * @param[in] infile File with the map
     * @throws std::logic_error if the file couldn't be read
     * @returns Vector of lines, each representing one row.
     */
    [[nodiscard]] static std::vector<std::string> read_map_file(const std::string & infile) ;

    /**
     * Validates size of the map
     * @param[in] map Vector of strings, each element representing one row of the map
     * @throws std::logic_error if the size of the map is incorrect
     */
    static void validate_map_size(const std::vector<std::string> & map);

    /**
     * Validates, if the map is surrounded by walls.
     * @param[in] wall Character representing the wall.
     * @param[in] map Vector of strings, each representing one row of the map
     * @returns Returns true, if the map is correctly surrounded, false otherwise
     */
    [[nodiscard]] static bool is_surrounded_by_walls(char wall, const std::vector<std::string> & map);

    /**
     * Method that creates a field according to the object, eg. creates field and possibly places an object on it.
     *      All static objects are created with default time to live of 5
     *      PacMan gets three lives at the beginning, every other object gets one
     *      PacMan, ghost and bullet gets attack power 1, 2, 3 respectively
     *      This method does NOT handle teleports.
     * @param[in] object Object to be placed on a new field or field to be created
     * @param[in] x x coordinate of the new field
     * @param[in] y y coordinate of the new field
     * @param[in] settings Current setting of the game
     * @param[in, out] new_game The game, into which will be the field placed
     * @throws std::logic_error If there are more than one pacman
     * @returns Shared pointer to field constructed according to given parameters
     */
    [[nodiscard]] static std::shared_ptr<CField> create_field(const std::string & object, size_t x, size_t y,
                                                              const CGameSettings & settings, CGame & new_game);

    /**
     * This method handles teleports. It validates if there is correct number of them and inserts them into the map.
     *      If there is more than two teleports, this method goes row by row and connects two closest ones every time
     * @param[in] string_map Vector of strings, where each string represents one row of the map
     * @param[out] map Map, into which the teleports will be inserted
     * @param[in] teleport_appearance Appearance of teleport
     * @param[in] settings Current settings to be used
     * @returns Returns true, if even(correct) number of teleports was on a map, false otherwise
     */
    static bool handle_teleports(const std::vector<std::string> & string_map, CMap & map, char teleport_appearance,
                                 const CGameSettings & settings);

    /**
     * Creates a game according to the map provided.
     * @param[in] appearance CObjectsAppearance object representing objects appearances
     * @param[in] map_rows Vector of strings, each representing one row in a map
     * @param[in] static_object_ttl Time to live of a static object
     * @throws std::logic_error if an error occurred
     * @returns CGame object created according to the map and appearances provided
     */
    [[nodiscard]] static std::shared_ptr<CGame> create_game(const CObjectsAppearance & appearance,
                                                            const std::vector<std::string> & map_rows,
                                                            const CGameSettings & settings);

    /**
     * Parses line consisting of new appearance of an object. Format: *object* '*appearance*'
     * @param[in] line Line to be parsed
     * @throws std::logic_error if the line has an invalid format
     * @returns Pair, where the first element is the object, and second is its appearance
     */
    [[nodiscard]] static std::pair<std::string, char> parse_line(const std::string & line);
};
