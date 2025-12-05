#include "./header/snake_game.hpp"
#include <fstream>
#include <iostream>

std::map<char, Tile> chara_tile{
    {'.',INVISIBLE_WALL},
    {' ', BLANK},
    {'#', WALL},
    {'&',SPAWN},
};

/**
* @brief Reads a Snaze input file into a vector of Boards.
* @param path Path to the input file
* @return Vector of Levels(boards) from the file
*/
void SnakeGame::read_file(std::string path) {

    std::ifstream file(path);
    std::string line;

    std::string algarism = "0123456789";

    Level level;
    std::vector<Level> result;

    int cont_pos = 0;

    while (getline(file, line)) {

        bool reading_maze = true;

        
        if (algarism.find(line[0]) != std::string::npos) {

            reading_maze = false;

            if (cont_pos != 0) {
                playable_levels.push_back(level);
            }

            cont_pos = 0;
            level = Level();

            int i = 0;

           
            std::string h;
            while (i < line.size() && line[i] != ' ') {
                h += line[i];
                i++;
            }

            i++; 
            
            std::string w;
            while (i < line.size() && line[i] != ' ') {
                w += line[i];
                i++;
            }

            int height = std::stoi(h);
            int width  = std::stoi(w);
            level.set_height(height); 
            level.set_width(width);

        }

      
        if (reading_maze) {
            for (int j = 0; j < (int)line.size(); ++j) {

                Position posi = { cont_pos , j };
                level.setTile(posi, chara_tile.at(line[j]));
                
            }
            cont_pos++;
        }
    }

    if (cont_pos != 0){
        playable_levels.push_back(level);
    }
    original_levels = playable_levels;
        

    
}

void SnakeGame::render(){
    std::cout << playable_levels[0].print_level();
}
