#include "level.hpp"
#include <vector>
#include <string>

class SnakeGame{
    std::vector<Level> playable_levels;
    public:
    std::vector<Level>  read_file(std::string path);
};