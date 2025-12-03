#include "level.hpp"
#include <vector>
#include <string>

class SnakeGame{
    std::vector<Level> playable_levels;
    public:
    bool read_file(std::string path);
};