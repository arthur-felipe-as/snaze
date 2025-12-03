#include "./header/level.hpp"
#include "iostream"

/*!
*
*/
std::map<char, Tile>Chara {
    {'.',INVISIBLE_WALL},
    {' ', BLANK},
    {'#', WALL},
    {'&',SPAWN},
};

/*! Returns true if the Position is inside the range of the maze
* @param p Position (lin,col) that will be checked
* @return false if p.lin is out of [0,height) or p.col is out of [0,width)
*/
bool Level::in_range(Position p){
    if(p.lin < 0 || p.lin >= height || p.col < 0 || p.col >= width){
        return false;
    }
    return true;
}

/*!
* Returns the tile on a given position
    @param p Position (lin,col) that will be checked
    @return Tile in the given position
!*/
Tile Level::at(Position p){
    if(not in_range(p)){
        throw std::out_of_range("Position out of the maze");
    }
    return maze_matrix[p.lin][p.col];
}

/*!
* Changes the value on a given position
    @param p Position (lin,col) that will be changed
    @param t Tile that it will change to
*/
void Level::setTile(Position p, Tile t){
    if(not in_range(p)){
        throw std::out_of_range("Position out of the maze");
    }
    maze_matrix[p.lin][p.col] = t;
}


/*! Sets a new width, true if the width is valid
*   @param new_width Width to be set
*   @return False if width is out of the range (0,100]
*/
bool Level::set_width(short new_width){
    if(new_width <= 0 || new_width > max_dimension){
        return false;
    }
    width = new_width;
    return true;
}


/*! Sets a new height, true if the height is valid
*   @param new_height height to be set
*   @return False if height is out of the range (0,100]
*/
bool Level::set_height(short new_height){
    if(new_height <= 0 || new_height > max_dimension){
        return false;
    }
    height = new_height;
    return true;
};

