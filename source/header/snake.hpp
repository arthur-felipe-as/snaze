#include "tiles_and_pos.hpp"
#include <deque>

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
    size_t total_lives;
    size_t current_lives;
    
    public:

    /**  
    * @brief Set`s snake body.
    */
    void setSnake(std::deque<Position> posnake);

    /** 
    * @brief Get the snake body. 
    */
    std::deque<Position> getSnake();

    /** 
    * @brief Move the snake in a direction. 
    */
    void moveSnake(std::deque<Position>& posnake, Position dir);

    /** 
    * @brief Extend the snake after eating. 
    */
    void eatSnake(std::deque<Position>& posnake);

};
