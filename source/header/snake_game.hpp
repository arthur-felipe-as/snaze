#include "level.hpp"
#include <vector>
#include "tiles_and_pos.hpp"

class SnakeGame{
    std::vector<Level> playable_levels;
    public:
    bool read_file(std::string path);
};