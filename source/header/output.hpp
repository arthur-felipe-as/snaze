#pragma once
#ifndef OUTPUT_HPP
#define OUTPUT_HPP

#include <string>
#include <vector>



namespace user
{


    /**
    * @brief Displays the help screen.
    */
    void help_screen();

    /**
    * @brief Prints a message to the console without a newline.
    * @param message The message to print default empty string
    */
    void print(const std::string& message = "");

    /**
    * @brief Prints a message to the console with a newline.
    * @param message The message to print default empty string
    */
    void printl(const std::string& message = "");
    
    void welcome(int numLevels,int numLives, int numFood);

} // user namespace

#endif // OUTPUT_HPP