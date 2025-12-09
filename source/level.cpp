#include "./header/level.hpp"
#include <sstream>
#include <deque>
#include <cstdlib> 
#include <ctime>  
#include <iostream>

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
Tile Level::at(Position p) const {  // Added const
    // if(not in_range(const_cast<Position>(p))){  // Cast needed for const method
    //     throw std::out_of_range("Position out of the maze");
    // }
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
void Level::set_width(short new_width){
    if(new_width <= 0 || new_width > max_dimension){
        return;
    }
    width = new_width;
}

/*! Sets a new height, true if the height is valid
*   @param new_height height to be set
*   @return False if height is out of the range (0,100]
*/
void Level::set_height(short new_height){
    if(new_height <= 0 || new_height > max_dimension){
        return;
    }
    height = new_height;
}

void Level::insert_solid(Position p){
    maze_solid.insert(p);
}

void Level::erase_solid(Position p){
    maze_solid.erase(p);
}

std::set<Position> Level::get_maze_solid(){
    return maze_solid;
}

void Level::insert_empty(Position p){
   maze_empty.insert(p);
}

void Level::erase_empty(Position p){
    maze_empty.erase(p);
}

std::set<Position> Level::get_maze_empty(){
    return maze_empty;
}

bool Level::check_colision(Position pos) const {
    if(maze_solid.find(pos) != maze_solid.end()){
        return true;
    }
    return false;
}

Position Level::create_food(){
    if(maze_empty.empty()){
        throw std::runtime_error("No empty positions available for food");
    }
    
    int num_rand = rand() % maze_empty.size();
    
    int cont = 0;
    for(Position pos : maze_empty){
        if(cont == num_rand){
            maze_matrix[pos.lin][pos.col] = FOOD;
      
            maze_empty.erase(pos);
            return pos;
        }
        cont++;
    }

    throw std::runtime_error("Failed to create food");
}

void Level::merge_snake(std::deque<Position> position_snake, Tile direction){
    for(size_t i = 0; i < position_snake.size(); ++i){
        short x = position_snake.at(i).lin;
        short y = position_snake.at(i).col;

        if(i == 0){
            maze_matrix[x][y] = direction;    
        }else{
            maze_matrix[x][y] = SNAKE_BODY;
        }
    }
}

std::map<Tile, std::string> tile_chara{
    {WALL,"█"}, {SNAKE_HEAD_UP, "V"}, {SNAKE_HEAD_DOWN, "Ʌ"}, 
    {SNAKE_HEAD_LEFT, ">"}, {SNAKE_HEAD_RIGHT, "<"}, {SPAWN, "&"},
    {FOOD, "@"}, {SNAKE_BODY, "●"}, {SNAKE_TAIL, "●"}, 
    {BLANK, " "}, {INVISIBLE_WALL, " "},
};

std::string Level::print_level(){
    std::ostringstream oss;
    
    for(size_t i = 0; i < height; ++i){
        for(size_t j = 0; j < width; ++j){
           oss << tile_chara.at(maze_matrix[i][j]);
        }
        oss << '\n';
    }
    return oss.str();
}