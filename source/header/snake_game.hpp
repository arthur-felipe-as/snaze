#ifndef SNAKE_GAME_HPP
#define SNAKE_GAME_HPP
#include "level.hpp"
#include <vector>
#include <string>

class SnakeGame{
    std::vector<Level> original_levels;
    std::vector<Level> playable_levels;
    size_t current_game;
    public:
    bool read_file(std::string path);
};
#endif