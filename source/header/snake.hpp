#ifndef SNAKE_HPP
#define SNAKE_HPP

#include "tiles_and_pos.hpp"
#include <deque>
#include <cstddef>

/**
 * @class snake
 * @brief Handle`s the snake body and movement.
 *
 * The snake is stored as a deque of Position where the front is the head and the back is the tail.
 */
class snake
{
    private:

   /** 
    * @brief Snake body positions (head = front, tail = back).
    */
    std::deque<Position> position_snake;
    Position spawn_point;
    Tile direction;
 
    
    public:

    /**  
    * @brief Set`s snake body.
    */
    void setSnake(const std::deque<Position>& posnake);

    /** 
    * @brief Get the snake body. 
    */
    const std::deque<Position>& getSnake();

    /**
    * @brief Set the direction of the snake. 
    */
    void setDirection(Tile dir);

    /**
    * @brief Get the direction of the snake. 
    */
    Tile getDirection();

    void set_spaw_point(Position pos);

    Position get_spaw_point();

    void bornSnake(std::deque<Position>& posnake,Position pos);
    /** 
    * @brief Move the snake in a direction. 
    */
    void moveSnake(std::deque<Position>& posnake, Position dir);

    /** 
    * @brief Extend the snake after eating. 
    */
    void eatSnake(std::deque<Position>& posnake);

};

#endif
