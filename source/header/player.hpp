#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <deque>
#include "tiles_and_pos.hpp"
class player
{
private:

    std::deque<Position> moves;

public:

    void set_moves(std::deque<Position> m);

    bool finds_solution();
    
    Position get_next_moves(); 
};

#endif