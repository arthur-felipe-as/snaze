#include "header/output.hpp"
#include "header/snake_game.hpp"
#include <iostream>
#include <algorithm>

/**
* @brief Prints the help screen for the Sudoku.
*/
void user::help_screen()
{
    std::cout << "Usage: snaze [<options>] <input_level_file>\n";
    std::cout << "  Game simulation options:\n";
    std::cout << "    --help          Print this help screen.\n";
    std::cout << "    --fps <num>     Number of frames (board) presented per second.\n";
    std::cout << "    --lives <num>     Number of lives the snake shall have. Default = 5.\n";
    std::cout << "    --food <num>     Number of food pallets for the entire simulation. Default = 10.\n";
    std::cout << "    --playertype <type>     Type of snake intelligence: backtracking, bfs. Default = backtracking.\n";
}

/**
* @brief Prints a message to the console without a newline.
*
* @param message The message to print.
*/
void user::print(const std::string& message)  { std::cout << message; }

/**
* @brief Prints a message to the console with a newline.
*
* @param message The message to print.
*/
void user::printl(const std::string& message) { std::cout << message << '\n'; }

/**
 * @brief Prints the welcome message
 * 
 * @param numLevels Number of levels of the simulation
 * @param numLives Number of lives of the simulation
 * @param numFood Number of foods of the simulation
 */
void user::welcome(int numLevels,int numLives, int numFood){
    std::cout << "\n";
    std::cout << "  ---> Welcome to the classic Snake Game <---\n";
    std::cout << "        copyright DIMAp/UFRN 2017-2025\n";
    for(int i = 0; i < 60; ++i){
        std::cout << "-";
    }
    std::cout << "\n";

    std::cout << " Levels loaded: " << numLevels << " | Snake lives: " << numLives << " | Apples to eat: " << numFood << "\n";
    std::cout << " Clear all levels to win the game. Good luck!!!\n";

    for(int i = 0; i < 60; ++i){
        std::cout << "-";
    }

    std::cout << "\n";

    std::cout << ">>> Press <ENTER> to start the game!\n\n";

   
}