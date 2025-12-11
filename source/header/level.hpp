#ifndef LEVEL_HPP
#define LEVEL_HPP
#include <array>
#include <set>
#include <vector>
#include <map>
#include <deque>
#include <string>
#include "tiles_and_pos.hpp"
#include <stdexcept>

/*! @class Level
* Represents a level in the snake simulation
!*/
class Level{
    public:
    static const short max_dimension = 100;
    
    private: 
    short height, width; //Height and Width of the maze
    std::array<std::array<Tile,max_dimension>,max_dimension> maze_matrix; //Matrix representing the maze
    std::set<Position> maze_solid; //Set that has the position of everything solid except the tail of the snake
    std::set<Position> maze_empty; //Set that has the position of everything empty
    Position spawn_point;
    bool in_range(Position p);
    
    public:

    Tile at(Position p) const;
    void setTile(Position p, Tile t);
    void set_width(short new_width);
    void set_height(short new_height);


    void set_spaw_point(Position pos);
    Position get_spaw_point();
    
    std::set<Position> get_maze_solid();
    std::set<Position> get_maze_empty();

    void insert_solid(Position p);
    void erase_solid(Position p);

    void insert_empty(Position p);
    void erase_empty(Position p);

    /* Returns the width */
    short check_width() const { return width; }
    
    /* Returns the height */
    short check_height() const { return height; }

    Position create_food();


    bool check_colision(Position pos) const;

    void merge_snake(std::deque<Position> position_snake, Tile direction);

    std::string print_level();
};
#endif