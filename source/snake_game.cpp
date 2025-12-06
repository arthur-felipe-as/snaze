#include "./header/snake_game.hpp"
#include "./header/snake.hpp"
#include "./header/level.hpp"
#include <fstream>
#include <iostream>

std::map<char, Tile> chara_tile{
    {'.',INVISIBLE_WALL},
    {' ', BLANK},
    {'#', WALL},
    {'&',SPAWN},
};

void SnakeGame::set_total_food(int number){
    total_food = number;
}

int SnakeGame::get_total_food(){
    return total_food;
}

void SnakeGame::set_current_lives(int number){
    current_lives = number;
}

int SnakeGame::get_current_lives(){
    return current_lives;
}

void SnakeGame::set_number_levels(int number){
    number_levels = number;
}

int SnakeGame::get_number_levels(){
    return number_levels;
}

void SnakeGame::set_current_game(int current){
    current_game = current;
}

int SnakeGame::get_current_game(){
    return current_game;
}

/**
* @brief Reads a Snaze input file into a vector of Boards.
* @param path Path to the input file
* @return Vector of Levels(boards) from the file
*/
void SnakeGame::read_file(std::string path) {

    std::ifstream file(path);
    std::string line;

    std::string algarism = "0123456789";

    std::vector<Level> result;

    int cont_pos = 0;
    
    int multiple_spawn_point = 0;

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
                Tile t = chara_tile.at(line[j]);
                if(t == SPAWN){
                    snk.set_spaw_point(posi);
                    multiple_spawn_point++;
                    if(multiple_spawn_point > 1){
                        std::__throw_out_of_range("More than 1 spawn point in the file.");}

                }else if(t == WALL || t == INVISIBLE_WALL || t == SNAKE_BODY || 
                         t == SNAKE_HEAD_UP || t == SNAKE_HEAD_DOWN || t == SNAKE_HEAD_LEFT || 
                         t == SNAKE_HEAD_RIGHT){

                    level.insert_solid(posi);
                    
                }else if(chara_tile.at(line[j]) != SNAKE_TAIL){
                    level.insert_empty(posi);
                    lastTail = posi;
                }
                level.setTile(posi, chara_tile.at(line[j]));
                
            }
            cont_pos++;
        }
    }

    if (cont_pos != 0){
        playable_levels.push_back(level);
    }
    
    original_levels = playable_levels;
   set_number_levels(original_levels.size());

    
}

void SnakeGame::initialize(){
    std::deque<Position> snakePos;
    snakePos = snk.getSnake();

    snk.bornSnake(snakePos,snk.get_spaw_point());
    
    original_levels[0].create_food();
    

    snk.setSnake(snakePos);
}

void SnakeGame::update(){
    std::deque<Position> snakePos;
    snakePos = snk.getSnake();
   Position mo = pla.get_next_moves();

    Position tail = *(snakePos.end()-1);
    short aux = tail.col;
    std::cout << aux;
    std::cout << tail.lin;
    tail.col = tail.lin;
    tail.lin = aux;
   
    snk.moveSnake(snakePos,mo);
    original_levels[current_game].setTile(lastTail,BLANK);
    
    snk.setDirection(SNAKE_HEAD_UP);
    original_levels[0].merge_snake(snk.getSnake(),snk.getDirection());
    //getAction
    //see if colision then level is over
    //see if eat food if yes see if level is over

     lastTail = tail;
    snk.setSnake(snakePos);
}

void SnakeGame::render(){

    
   std::cout << "Lives: ";
   for(int i = 0; i < current_lives; ++i){
        std::cout << "❤";
   }

   std::cout << " | Score: 200" << " | Food eaten: " << snk.getSnake().size()-1 << " of " << get_total_food() << "\n\n";

   std::cout << original_levels[0].print_level() << "\n";
   
   for(int i = 0; i < 60; ++i){
    std::cout << "-";
   }
   std::cout << "\n\n";
}
