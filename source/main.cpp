#include "header/running_options.hpp"
#include "header/output.hpp"
#include "header/snake_game.hpp"

#include <iostream>


int main(int argc, char* argv[]) {

  // SnazeSimulation is a singleton.
 // SnazeSimulation::initialize(argc, argv);
  // The Game Loop.
  // while (not SnazeSimulation::is_over()) {
  //   SnazeSimulation::process_events();
  //   SnazeSimulation::update();
  //   SnazeSimulation::render();
  // }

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

    SnakeGame snk;
    snk.read_file(args.second.file_path);
    snk.render();

  return 0;

}

