#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "level.hpp"
#include <deque>
#include <set>

class player {
private:
    std::deque<Position> moves;

public:
 
    void set_moves(std::deque<Position> m);
    std::deque<Position> get_moves();

    bool finds_solution(std::deque<Position> snakePos,std::set<Position> maze_solid,Position food, Level ll);

    std::deque<Position> backtracking_maze(std::deque<Position> snakePos, 
                                        std::deque<Position> move,
                                        std::set<Position> maze_solid, 
                                        std::set<Position> maze_passed,
                                        Position food, 
                                        Level ll);


    bool finds_solution_bfs(std::deque<Position> snakePos,std::set<Position> maze_solid,Position food, Level ll);
    std::deque<Position> bfs_pathfind(std::deque<Position> snakePos, 
                                        std::set<Position> maze_solid, 
                                        Position food, 
                                        Level ll);
    

    void set_next_move(Position pos);
    Position get_next_move();
  
};

#endif