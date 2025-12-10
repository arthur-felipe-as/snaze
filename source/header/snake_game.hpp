#ifndef SNAKE_GAME_HPP
#define SNAKE_GAME_HPP
#include "level.hpp"
#include "snake.hpp"
#include "player.hpp"
#include <vector>
#include <string>
#include <cstddef>

class SnakeGame{
    private:
    int food_count = 0;  
    std::vector<Level> original_levels;
    std::vector<Level> playable_levels;
    
    int number_levels = 0;
    int current_game = 0;
    int total_food = 10;      
    int current_lives = 5;
    std::string typeP;    

    bool game_over = false;
    
    Position lastTail;        
    
    public:
    snake snk;
    Level level;
    player pla;

    void set_player_type(std::string type);
    std::string get_player_type();

    void set_game_over(bool over);
    bool get_game_over();

    void set_number_levels(int number);
    int get_number_levels();

    void set_current_game(int current);
    int get_current_game();

    void set_total_food(int number);
    int get_total_food();

    void set_current_lives(int number);
    int get_current_lives();
    
    void erase_tile_spawn();
   
    Tile find_direction(Position next_move, Position head);


    void read_file(std::string path);
    void initialize();
    void update();
    void render();
};
#endif