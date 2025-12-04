#include <array>
#include <map>
#include "tiles_and_pos.hpp"
#include <stdexcept>

std::map<char, Tile>Chara {
    {'.',INVISIBLE_WALL},
    {' ', BLANK},
    {'#', WALL},
    {'&',SPAWN},
};

/*! @class Level
* Represents a level in the snake simulation
!*/
class Level{
    public:
    static const short max_dimension = 100;
    private:
    Position spawn_point;
    short height, width; //Height and Width of the maze
    std::array<std::array<Tile,max_dimension>,max_dimension> maze_matrix; //Matrix representing the maze
    bool in_range(Position p);
    public:
    Tile at(Position p);
    void setTile(Position p, Tile t);
    bool set_width(short new_width);
    bool set_height(short new_height);
    /* Returns the width
    */
    short check_width(){ return width; }
    /* Returns the height
    */
    short check_height(){ return height; }
};