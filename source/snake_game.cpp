#include "./header/snake_game.hpp"
#include "./header/snake.hpp"
#include "./header/level.hpp"
#include <fstream>
#include <iostream>

/**
 * @brief Associates character in the .dat file to Tile enum
 * 
 */
std::map<char, Tile> chara_tile{
    {'.',INVISIBLE_WALL},
    {' ', BLANK},
    {'#', WALL},
    {'&',SPAWN},
};

/**
 * @brief Changes the player type
 * 
 * @param type Type to be changed 
 */
void SnakeGame::set_player_type(std::string type){
    typeP = type;
}

/**
 * @brief Returns the player type
 * 
 * @return std::string Player type in string
 */
std::string SnakeGame::get_player_type(){
    return typeP;
}

/**
 * @brief Sets the game to over
 * 
 * @param over Boolean that determines if the game is over
 */
void SnakeGame::set_game_over(bool over){
    game_over = over;
}

/**
 * @brief Returns if the game is over
 */
bool SnakeGame::get_game_over(){
    return game_over;
}

/**
 * @brief Sets the total food number
 * 
 * @param number Number of foods to be set
 */
void SnakeGame::set_total_food(int number){
    total_food = number;
}

/**
 * @brief Returns total food member
 * 
 * @return int Total foods
 */
int SnakeGame::get_total_food(){
    return total_food;
}

/**
 * @brief Changes the current lives
 * 
 * @param number New number of lives
 */
void SnakeGame::set_current_lives(int number){
    current_lives = number;
}

/**
 * @brief returns the current lives
 */
int SnakeGame::get_current_lives(){
    return current_lives;
}

/**
 * @brief Changes the number of levels
 */
void SnakeGame::set_number_levels(int number){
    number_levels = number;
}

/**
 * @brief Returns the number of levels
 */
int SnakeGame::get_number_levels(){
    return number_levels;
}

/**
 * @brief Changes current game
 */
void SnakeGame::set_current_game(int current){
    current_game = current;
}

/**
 * @brief Returns the current game
 */
int SnakeGame::get_current_game(){
    return current_game;
}

/**
 * @brief Erases the spawn point
 */
void SnakeGame::erase_tile_spawn(){
    Position spawn_position = original_levels[current_game].get_spaw_point();
    if(original_levels[current_game].at(spawn_position) == SPAWN){
        original_levels[current_game].setTile(spawn_position ,BLANK);
    }
    
}

/**
 * @brief Returns the direction the snake is facing
 * 
 * @param next_move Move the snake is going to make
 * @param head Position of the head of the snake
 * @return Tile Tile of the direction of the snake
 */
Tile SnakeGame::find_direction(Position next_move, Position head){
    int dx = next_move.lin - head.lin;
    int dy = next_move.col - head.col;

    if(dx == 1 && dy == 0) return SNAKE_HEAD_DOWN;
    if(dx == -1 && dy == 0) return SNAKE_HEAD_UP;
    if(dx == 0 && dy == 1) return SNAKE_HEAD_RIGHT;
    if(dx == 0 && dy == -1) return SNAKE_HEAD_LEFT;
    
    return SNAKE_HEAD_UP;
}

/**
 * @brief Reads a file
 * 
 * @param path Path to the file to be read
 */
void SnakeGame::read_file(std::string path) {
    std::ifstream file(path);
    if(!file.is_open()){
        throw std::runtime_error("Could not open file: " + path);
    }
    
    std::string line;
    std::string algarism = "0123456789";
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
                Position posi = { cont_pos, j };
                Tile t = chara_tile.at(line[j]);
                
                if(t == SPAWN){
                    level.set_spaw_point(posi);
                    level.insert_empty(posi);
                } else if(t == WALL || t == INVISIBLE_WALL){
                    level.insert_solid(posi);
                } else if(t == BLANK){
                    level.insert_empty(posi);
                }
                
                level.setTile(posi, t);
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

/**
 * @brief Initializes the game
 * 
 */
void SnakeGame::initialize(){
    std::deque<Position> snakePos;

    if (snakePos.size() != 0)
        pla.set_next_move(snakePos.at(0));

    snk.bornSnake(snakePos, original_levels[current_game].get_spaw_point());
    
   
    original_levels[current_game].insert_solid(snakePos.front());
    original_levels[current_game].erase_empty(snakePos.front());
    
   
    Position food_at = original_levels[current_game].create_food();
    
    auto temp_solid = original_levels[current_game].get_maze_solid();
    for(const auto& seg : snakePos){
        temp_solid.insert(seg);
    }
    bool found;
    if(get_player_type() == "backtracking"){
      
         found = pla.finds_solution(snakePos,original_levels[current_game].get_maze_solid(),food_at,original_levels[current_game]);
    }else if(get_player_type() == "bfs"){

         found = pla.finds_solution_bfs(snakePos,original_levels[current_game].get_maze_solid(),food_at,original_levels[current_game]);
    }else{
        std::__throw_out_of_range("Player Type Invalid!!!");
        return;
    }
    if(!found){
        std::cout << "\nWarning: No path to food from spawn!\n";
    }
   
    
    snk.setSnake(snakePos);
    
    original_levels[current_game].merge_snake(snk.getSnake(), SNAKE_HEAD_RIGHT);
}

/**
 * @brief Updates the state of the game
 * 
 */
void SnakeGame::update(){
    erase_tile_spawn();
    
    if(pla.get_moves().size() == 0){
        game_over = true;
        std::cout << "\nNo moves left!\n";
        return;
    }

    std::deque<Position> snakePos = snk.getSnake();
    Position next_move = pla.get_next_move();
    Position old_tail = snakePos.back();
    
    snk.setDirection(find_direction(next_move, snakePos.front()));

    Tile next_tile = original_levels[current_game].at(next_move);

    if(next_tile == WALL || next_tile == INVISIBLE_WALL){
        current_lives--;
        std::cout << "\nHit wall! Lives remaining: " << current_lives << "\n";
        
        if(current_lives <= 0){
            game_over = true;
            std::cout << "Game Over!\n";
        } else {
            std::cout << "Respawning...\n";
            original_levels[current_game] = playable_levels[current_game];
            food_count = 0;
            snakePos.clear();
            initialize();
        }
        return;
    }
    
  
    for(size_t i = 0; i < snakePos.size() - 1; i++){
        if(snakePos[i].lin == next_move.lin && snakePos[i].col == next_move.col){
            current_lives--;
            std::cout << "\nBit itself! Lives remaining: " << current_lives << "\n";
            
            if(current_lives <= 0){
                game_over = true;
                std::cout << "Game Over!\n";
            } else {
                std::cout << "Respawning...\n";
                original_levels[current_game] = playable_levels[current_game];
                food_count = 0;
                snakePos.clear();
                initialize();
            }
            return;
        }
    }
    
    bool ate_food = (next_tile == FOOD);
    
 
    if(ate_food){
        snk.eatSnake(snakePos);  
        food_count++;
    }
    snk.moveSnake(snakePos, next_move);
   
    if(!ate_food){
        original_levels[current_game].setTile(old_tail, BLANK);
        original_levels[current_game].erase_solid(old_tail);
        original_levels[current_game].insert_empty(old_tail);
    }
    
    original_levels[current_game].insert_solid(next_move);
    original_levels[current_game].erase_empty(next_move);
    
    snk.setSnake(snakePos);
    original_levels[current_game].merge_snake(snk.getSnake(), snk.getDirection());
    

    if(food_count >= get_total_food()){
        std::cout << "\nLevel Complete!\n";
        if(current_game < playable_levels.size()){
            current_game++;
            if(current_game == playable_levels.size()){
                game_over = true;
                return;
            }
            food_count = 0;
            initialize();
        }
        else{
            game_over = true;
        }
        return;
    }
    
  
    if(ate_food){
      
        Position food_at;
        bool found_reachable = false;
        int attempts = 0;
        const int MAX_ATTEMPTS = 50;
        
        while(!found_reachable && attempts < MAX_ATTEMPTS){
    
            food_at = original_levels[current_game].create_food();
            
          
            auto temp_solid = original_levels[current_game].get_maze_solid();
            for(const auto& seg : snakePos){
                temp_solid.insert(seg);
            }
                if(get_player_type() == "backtracking"){
                    found_reachable = pla.finds_solution(snakePos,
                                                    temp_solid,
                                                    food_at,
                                                    original_levels[current_game]);
                }else if(get_player_type() == "bfs"){
                     found_reachable = pla.finds_solution_bfs(snakePos,
                                               temp_solid,
                                               food_at,
                                               original_levels[current_game]);
                }
            
            if(!found_reachable){
               
                original_levels[current_game].setTile(food_at, BLANK);
                original_levels[current_game].insert_empty(food_at);
                attempts++;
            }
        }
        
        if(!found_reachable){
            current_lives--;
            std::cout << "\nNo reachable food position! Lives remaining: " << current_lives << "\n";
            
            if(current_lives <= 0){
                game_over = true;
                std::cout << "Game Over!\n";
            } else {
                std::cout << "Respawning...\n";
                original_levels[current_game] = playable_levels[current_game];
                snakePos.clear();
                initialize();
            }
        }
    }
}

/**
 * @brief Renders the game
 * 
 */
void SnakeGame::render(){
    if(game_over){return;}
    std::cout << "\n\n";
    
    std::cout << "Lives: ";
    for(int i = 0; i < current_lives; ++i){
        std::cout << "❤ ";
    }

    int eaten = food_count;
    std::cout << " | Score: " << eaten * 80 
              << " | Food eaten: " << eaten 
              << " of " << get_total_food() << "\n\n";

    for(int i = 0; i < 60; ++i){
        std::cout << "-";
    }
    std::cout << "\n";

    std::cout << original_levels[current_game].print_level() << "\n";
   
    for(int i = 0; i < 60; ++i){
        std::cout << "-";
    }
    std::cout << "\n";
}