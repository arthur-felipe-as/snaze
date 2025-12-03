#include "header/running_options.hpp"
#include <string>
#include <utility>
#include <iostream>

namespace user
{
    std::pair<user::CLIParseExitCode, user::RunningOptions> parse_cli(int argc, char* argv[])
    {
        user::RunningOptions result{}; // Creates parse result.

        if(argc <= 1)
        {
            return std::make_pair(user::CLIParseExitCode::HELP, result); // Returning current result with Help exit code.   
        }

        for(int i = 1; i < argc; ++i)
        {
            std::string arg = argv[i];

            if(arg == "-h" || arg == "--help")
            {
                return std::make_pair(user::CLIParseExitCode::HELP, result); // Returning current result with Help exit code.
            }

            if(arg == "--fps"){


                if (i + 1 >= argc) 
                {
                    return { CLIParseExitCode::INVALID_ARGUMENT, result };
                }

                std::string value = argv[++i];

                int parse;

                try
                {
                    parse = std::stoi(value); // Try parse string argument to int.
                }
                catch(const std::exception& e) // Exception caught.
                {
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }

                if (parse < 0) // New check count is less than 0.
                {
                    // INVALID CHECK COUNT.
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }
                result.fps = parse;

                continue;
            }

            if(arg == "--lives"){


                if (i + 1 >= argc) 
                {
                    return { CLIParseExitCode::INVALID_ARGUMENT, result };
                }

                std::string value = argv[++i];

                int parse;

                try
                {
                    parse = std::stoi(value); // Try parse string argument to int.
                }
                catch(const std::exception& e) // Exception caught.
                {
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }

                if (parse < 0) // New check count is less than 0.
                {
                    // INVALID CHECK COUNT.
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }
                result.lives = parse;

                continue;
            }


            if(arg == "--food"){


                if (i + 1 >= argc) 
                {
                    return { CLIParseExitCode::INVALID_ARGUMENT, result };
                }

                std::string value = argv[++i];

                int parse;

                try
                {
                    parse = std::stoi(value); // Try parse string argument to int.
                }
                catch(const std::exception& e) // Exception caught.
                {
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }

                if (parse < 0) // New check count is less than 0.
                {
                    // INVALID CHECK COUNT.
                    return std::make_pair(user::CLIParseExitCode::INVALID_ARGUMENT, result); // Returning current result with Invalid Argument exit code.
                }
                result.food = parse;

                continue;
            }


            if(arg == "--playertype"){

            if (i + 1 >= argc) 
                {
                    return { CLIParseExitCode::INVALID_ARGUMENT, result };
                }

                std::string type = argv[++i];

                result.player_type = type;

                continue;
            }


            if(arg == "--playertype"){

            if (i + 1 >= argc) 
                {
                    return { CLIParseExitCode::INVALID_ARGUMENT, result };
                }

                std::string type = argv[++i];

                result.player_type = type;

                continue;
            }

            result.file_path = arg;        
        }
        return std::make_pair(user::CLIParseExitCode::SUCCESS, result); // Returning parsed result with Success exit code.
    }
}