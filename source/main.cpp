#include "header/running_options.hpp"
#include "header/output.hpp"
#include "header/snake_game.hpp"
#include "header/player.hpp"

#include <iostream>


int main(int argc, char* argv[]) {

  // SnazeSimulation is a singleton.
 // SnazeSimulation::initialize(argc, argv);
  // The Game Loop.
 

  std::pair<user::CLIParseExitCode, user::RunningOptions> args = user::parse_cli(argc, argv);

  if (args.first == user::CLIParseExitCode::HELP)
    {
        user::help_screen();
        return EXIT_SUCCESS;
    }
    else if (args.first == user::CLIParseExitCode::INVALID_ARGUMENT)
    {
        user::print("Invalid argument!");
        return EXIT_FAILURE;
    }

    SnakeGame snkg;
    snkg.set_current_lives(args.second.lives);
    snkg.set_total_food(args.second.food);
    snkg.read_file(args.second.file_path);
    
    user::welcome(snkg.get_number_levels(),args.second.lives,args.second.food);
    snkg.render();
    
    std::cin.get();

  snkg.initialize();
  
  
  snkg.update();
  snkg.render();
  snkg.update();
  snkg.render();
  snkg.update();
  snkg.render();

  return 0;

}

