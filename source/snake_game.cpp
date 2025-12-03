#include "./header/snake_game.hpp"
#include <fstream>

bool SnakeGame::read_file(std::string path){
    std::ifstream file(path);    
    std::string line{};
    std::string algarism = "1234567890";
    int index{};
    while(getline(file,line)){
        
        
        bool reading_maze = true;
        //Checks if first character is a number
        for(char it : algarism){
            if(line[0] == it){
                reading_maze = false;
                break;
            }
        }

        if(not reading_maze){
           Level new_level{};
           int i{};
           std::string new_number{};
            while(line[i] != ' '){
                i++;
                new_number += line[i];
            }
            new_level.set_height(std::stoi(new_number));
            while(line[i] == ' '){
                i++;
            }
            new_number = "";
            while(line[i] != ' '){
                i++;
                new_number += line[i];
            }
            new_level.set_height(std::stoi(new_number));
        }
        
    }
}