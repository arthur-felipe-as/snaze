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

void SnakeGame::set_game_over(bool over){
    game_over = over;
}

bool SnakeGame::get_game_over(){
    return game_over;
}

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

Tile SnakeGame::find_direction(Position next_move, Position head){
    int x = head.col;
    int y = head.lin;

    int x1 = next_move.col;
    int y1 = next_move.lin;

    if(x == x1 && y < y1){
        return SNAKE_HEAD_RIGHT;
    }

    if(x == x1 && y > y1){
        return SNAKE_HEAD_LEFT;
    }

    if(x < x1 && y == y1){
        return SNAKE_HEAD_DOWN;
    }

    if(x > x1 && y == y1){
        return SNAKE_HEAD_UP;
    }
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
    Position food_at;
 
    food_at = original_levels[current_game].create_food();
    
   
   pla.finds_solution(snakePos,original_levels[current_game].get_maze_solid(),food_at,
   original_levels[current_game].check_height(),original_levels[current_game].check_width(),original_levels[current_game]);
    
    snk.setSnake(snakePos);
}

void SnakeGame::update(){
    //pode tirar depois
 

    if(pla.get_moves().size() == 0){
        game_over = true;
        return;
    }

    std::deque<Position> snakePos;
    snakePos = snk.getSnake();
  
   Position mo = pla.get_next_move();

     snk.setDirection(find_direction(mo,snakePos.at(0)));

    Position ax;
    ax.lin = mo.col;
    ax.col = mo.lin;
    std::cout <<original_levels[current_game].at(ax) << " " << mo.lin << " " << mo.col;
    original_levels[current_game].get_maze_solid();
    
    if(original_levels[current_game].at(ax) == FOOD){
        
        snk.eatSnake(snakePos);
        
        if(snakePos.size() -1 == get_total_food()){
            game_over = true;
    std::cout << "acabou por comida";
        }

        Position food_at;
   food_at = original_levels[current_game].create_food();
    

   pla.finds_solution(snakePos,original_levels[current_game].get_maze_solid(),food_at,
   original_levels[current_game].check_height(),original_levels[current_game].check_width(),original_levels[current_game]);
    
        
    }

        if(original_levels[current_game].check_colision(mo)){
        game_over = true;
        std::cout << " acabou por colisao";
        return;
    }
    
    snk.moveSnake(snakePos,mo);
    //  original_levels[current_game].erase_solid(lastTail);
    //     original_levels[current_game].insert_solid(mo);
    for(short i = 0; i < original_levels[current_game].check_height();++i){
        for(short j =0; j < original_levels[current_game].check_width();++j){
            std::cout << original_levels[current_game].at({i,j});
        }
    }
    Position tail = *(snakePos.end()-1);
    short aux = tail.col;
    tail.col = tail.lin;
    tail.lin = aux;


    
    //getAction

 
    original_levels[current_game].setTile(lastTail,BLANK);
    
   
    //see if eat food if yes see if level is over

     lastTail = tail;
    
    snk.setSnake(snakePos);
    original_levels[current_game].merge_snake(snk.getSnake(),snk.getDirection());
   
}

void SnakeGame::render(){
    
   std::cout << "Lives: ";
   for(int i = 0; i < current_lives; ++i){
        std::cout << "❤";
   }

    int eaten = snk.getSnake().size();
    if (eaten > 0) {
        eaten -= 1;
    }
    std::cout << " | Score: " << eaten*80 << " | Food eaten: " << eaten << " of " << get_total_food() << "\n\n";

   for(int i = 0; i < 60; ++i){
    std::cout << "-";
   }
   std::cout << "\n";

   std::cout << original_levels[0].print_level() << "\n";
   
   for(int i = 0; i < 60; ++i){
    std::cout << "-";
   }
   std::cout << "\n";
}
