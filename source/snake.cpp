#include "header/snake.hpp"
#include <vector>

/**
 * @brief Set the snake`s body.
 */
void snake::setSnake(const std::deque<Position>& posnake)
{
    position_snake = posnake;
}

/**
 * @brief Get the snake body.
 */
const std::deque<Position>& snake::getSnake()
{
    return position_snake;
}

/**
* @brief Set the direction of the snake. 
*/
void snake::setDirection(Tile dir)
{
    direction = dir;
}

/**
* @brief Get the direction of the snake. 
*/
Tile snake::getDirection()
{
    return direction;
}

void snake::set_spaw_point(Position pos){
    spawn_point = pos;
}

Position snake::get_spaw_point(){
    return spawn_point;
}

void snake::bornSnake(std::deque<Position>& posnake, Position dir)
{
    short aux = dir.col;
    dir.col  = dir.lin;
    dir.lin = aux; 
    posnake.push_back(dir);
    
}

/**
 * @brief Move the snake by removing the tail and adding a new head.
 *
 * @param posnake Snake body deque.
 * @param dir New head position.
 */
void snake::moveSnake(std::deque<Position>& posnake, Position dir)
{   
    posnake.pop_back();
    posnake.push_front(dir);
}


/**
 * @brief Grow the snake by duplicating the last segment.
 *
 * @param posnake Snake body deque.
 */
void snake::eatSnake(std::deque<Position>& posnake)
{   
    if (posnake.empty()) return;
    Position last = posnake.back();
    posnake.push_back(last);
}