#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <deque>
#include <set>
#include "level.hpp"
#include "tiles_and_pos.hpp"
class player
{
private:

    std::deque<Position> moves;

public:
    Level lv;
    void set_moves(std::deque<Position> m);

    std::deque<Position> get_moves();

    bool finds_solution(std::deque<Position> snakePos,std::set<Position> maze_solid,Position food,int height,int witdh,Level lv);

    std::deque<Position> backtracking_maze(std::deque<Position> snakePos, std::deque<Position> move,std::set<Position> maze_solid, std::set<Position> maze_passed,Position food,int height,int witdh,Level lv);

    void set_next_move(Position pos);
    
    Position get_next_move(); 
};

#endif