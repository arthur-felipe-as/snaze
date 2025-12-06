#include "header/running_options.hpp"
#include "header/output.hpp"
#include "header/snake_game.hpp"
#include "header/player.hpp"

#include <iostream>
#include <cstdlib> 
#include <chrono>
#include <thread>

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
    snkg.pla.set_next_move({3,9});
    snkg.pla.finds_solution();
  
    
    user::welcome(snkg.get_number_levels(),args.second.lives,args.second.food);
    snkg.render();
    
    std::cin.get();




  snkg.initialize();
  snkg.update();
  snkg.render();

  //loop
  snkg.set_game_over(false);
  while(!snkg.get_game_over()){
    snkg.update();
    snkg.render();

    std::this_thread::sleep_for(std::chrono::milliseconds(10000/args.second.fps));
  }
 


  return 0;

}

