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

void Level::set_spaw_point(Position pos){
    spawn_point = pos;
}

Position Level::get_spaw_point(){
    return spawn_point;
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

/**
 * @brief Inserts position in maze_solid
 * 
 * @param p Position to be inserted
 */
void Level::insert_solid(Position p){
    maze_solid.insert(p);
}

/**
 * @brief Erases a position from maze_solid 
 * 
 * @param p Position to be erased
 */
void Level::erase_solid(Position p){
    maze_solid.erase(p);
}

/**
 * @brief Returns the maze_solid
 * 
 * @return std::set<Position> maze_solid
 */
std::set<Position> Level::get_maze_solid(){
    return maze_solid;
}

/**
 * @brief Inserts position in maze_empty
 * 
 * @param p Position to be inserted
 */
void Level::insert_empty(Position p){
   maze_empty.insert(p);
}

/**
 * @brief Erases a position from maze_empty 
 * 
 * @param p Position to be erased
 */
void Level::erase_empty(Position p){
    maze_empty.erase(p);
}

/**
 * @brief Returns the maze_empty
 * 
 * @return std::set<Position> maze_empty
 */
std::set<Position> Level::get_maze_empty(){
    return maze_empty;
}

/**
 * @brief Checks if a given position is solid
 * 
 * @param pos Position to be checked
 * @return true if is solid
 * @return false otherwise
 */
bool Level::check_colision(Position pos) const {
    if(maze_solid.find(pos) != maze_solid.end()){
        return true;
    }
    return false;
}

/**
 * @brief Creates a food in a random location
 * 
 * @return Position Position the food spawns in
 */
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

/**
 * @brief Associates Positions of a snake with their respecitve tile enums
 * 
 * @param position_snake Deque with the positions of the snake
 * @param direction Tile that represents the direction the snake is facing
 */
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

/**
 * @brief Map that associates Tiles with the characters used to print it
 * 
 */
std::map<Tile, std::string> tile_chara{
    {WALL,"█"}, {SNAKE_HEAD_UP, "V"}, {SNAKE_HEAD_DOWN, "Ʌ"}, 
    {SNAKE_HEAD_LEFT, ">"}, {SNAKE_HEAD_RIGHT, "<"}, {SPAWN, "&"},
    {FOOD, "@"}, {SNAKE_BODY, "●"}, {SNAKE_TAIL, "●"}, 
    {BLANK, " "}, {INVISIBLE_WALL, " "},
};

/**
 * @brief Creates a string to print a level
 * 
 * @return std::string Level in string form
 */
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