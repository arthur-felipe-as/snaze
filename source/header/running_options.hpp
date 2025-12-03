#pragma once
#ifndef RUNNING_OPTIONS_HPP
#define RUNNING_OPTIONS_HPP

#include <string>
#include <utility>

namespace user
{

    /**
    * @struct RunningOptions
    * @brief Stores runtime options for the game.
    *
    * Contains the number of checks available to the player and the input file path.
    */
    struct RunningOptions
    {   
        
        

        static constexpr int DEFAULT_FPS   = 60; /**< Default frame per seconds count */
        static constexpr int DEFAULT_LIVES = 5; /**< Default snake lives counter */
        static constexpr int DEFAULT_FOOD  = 10; /**< Default food counter */

        static constexpr const char* DEFAULT_PLAYER_TYPE = "backtracking"; /**< Default player type */

        int fps     = DEFAULT_FPS; /**< Optional frame per seconds count */
        int lives   = DEFAULT_LIVES; /**< Optional snake lives counter */
        int food    = DEFAULT_FOOD;/**< Optional food counter */

        std::string player_type = DEFAULT_PLAYER_TYPE;/**< Optional player type */

        
        std::string file_path; /**<Path to input file */

        /**
        * @brief Default constructor that initializes values with defaults.
        */
        // Default constructor OK (values already initialized above)
        RunningOptions() = default;
        
         // Constructor for CLI overrides optional
        RunningOptions(int fps, int lives, int food, std::string player_type, std::string file_path)
            : fps(fps), lives(lives), food(food), player_type(std::move(player_type)), file_path(std::move(file_path))
        {}
    }; // RunningOptions struct

    /**
    * @enum CLIParseExitCode
    * @brief Exit codes returned from parsing command-line arguments.
    */
    enum class CLIParseExitCode
    {
        SUCCESS          = 0,
        HELP             = 1,
        INVALID_ARGUMENT = 2
    };

    /**
    * @brief Parses command line arguments and returns the resulting options.
    * @param argc Number of arguments
    * @param argv Array of argument strings
    * @return A pair containing the exit code and the parsed RunningOptions
    */
    std::pair<CLIParseExitCode, RunningOptions> parse_cli(int argc, char* argv[]); // Function to parse arguments

} // user namespace

#endif // RUNNING_OPTIONS_HPP 