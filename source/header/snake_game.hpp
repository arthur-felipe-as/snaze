#ifndef SNAKE_GAME_HPP
#define SNAKE_GAME_HPP
#include "level.hpp"
#include "snake.hpp"
#include "player.hpp"
#include <vector>
#include <string>
#include <cstddef>

class SnakeGame{
    std::vector<Level> original_levels;
    std::vector<Level> playable_levels;
    
    int number_levels;
    int current_game;
    int total_food;
    int current_lives;
    
    public:
    Position lastTail;
    snake snk;
    Level level;
    player pla;

    void set_number_levels(int number);
    int get_number_levels();

    void set_current_game(int current);
    int get_current_game();

    void set_total_food(int number);
    int get_total_food();

    void set_current_lives(int number);
    int get_current_lives();
    
    void read_file(std::string path);
    void initialize();
    void update();
    void render();
};
#endif