#include "header/running_options.hpp"
#include "header/output.hpp"
#include "header/snake_game.hpp"
#include "header/player.hpp"

#include <iostream>
#include <cstdlib> 
#include <cstring>
#include <ctime>
#include <chrono>
#include <thread>

int main(int argc, char* argv[]) {

    srand(time(0));

    std::pair<user::CLIParseExitCode, user::RunningOptions> args = user::parse_cli(argc, argv);

    if (args.first == user::CLIParseExitCode::HELP)
    {
        user::help_screen();
        return EXIT_SUCCESS;
    }
    else if (args.first == user::CLIParseExitCode::INVALID_ARGUMENT)
    {
        user::print("Invalid argument!\n");
        return EXIT_FAILURE;
    }

    try {
        SnakeGame snkg;
        snkg.set_current_lives(args.second.lives);
        snkg.set_total_food(args.second.food);
        snkg.set_player_type(args.second.player_type);
        snkg.read_file(args.second.file_path);
        
        user::welcome(snkg.get_number_levels(), args.second.lives, args.second.food);
        snkg.render();
        
        std::cout << ">>> Press <ENTER> to start the game!\n";
        std::cin.get();
        snkg.erase_tile_spawn();
        snkg.initialize();
        snkg.render();
        
     
        int frame_delay = 1000 / args.second.fps;

        // Game loop
        snkg.set_game_over(false);
        while(!snkg.get_game_over()){
            snkg.update();
            snkg.render();
            
            std::this_thread::sleep_for(std::chrono::milliseconds(frame_delay));
        }
        
        std::cout << "\n=== Game Ended ===\n";
        
        if(snkg.get_current_lives() <= 0){
            std::cout << "You lost all your lives!\n";
        } else {
            std::cout << "Congratulations!\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: ";
        if(strcmp(e.what(), "map::at") == 0){
            std::cout << "Unknown character on one of the maps" << std::endl;
        }
        else{
            std::cerr << e.what() << std::endl;
        }
        
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}