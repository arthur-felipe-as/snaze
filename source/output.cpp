#include "header/output.hpp"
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
    std::cout << "    --playertype <type>     Type of snake intelligence: random, backtracking. Default = backtracking.\n";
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