#include "header/player.hpp"
#include "header/level.hpp"
#include <deque>
#include <iostream>
#include <set>

void player::set_moves(std::deque<Position> m){
    moves = m;
}

std::deque<Position> player::get_moves(){
    return moves;
}

void player::set_next_move(Position pos){
    moves.push_back(pos);
}

Position player::get_next_move(){
    Position result = moves.at(0);
    moves.pop_front();
    return result;
}

bool player::finds_solution(std::deque<Position> snakePos, std::set<Position> maze_solid, 
                           Position food, int height, int width, const Level& lv){
    std::set<Position> maze_passed;
    std::deque<Position> move;
    
    auto result = backtracking_maze(snakePos, move, maze_solid, maze_passed, 
                                   food, height, width, lv);

    if (!result.empty()) {
        set_moves(result);
        return true;
    }

    return false;
}

std::deque<Position> player::backtracking_maze(
    std::deque<Position> snakePos,
    std::deque<Position> move, 
    std::set<Position> maze_solid, 
    std::set<Position> maze_passed,
    Position food, 
    int height, 
    int width, 
    const Level& ll) {
    
    Position head = snakePos.front();
    

    if(head.lin == food.lin && head.col == food.col) {
        return move;
    }
 

    int dirLin[4] = {1, -1, 0, 0};
    int dirCol[4] = {0, 0, 1, -1};

    for(int i = 0; i < 4; ++i) {
        Position next;
        next.lin = head.lin + dirLin[i];
        next.col = head.col + dirCol[i];
        
       
        if(next.lin < 0 || next.lin >= height) continue;
        if(next.col < 0 || next.col >= width) continue;
        

        if(maze_passed.count(next)) continue;
        
      
        Tile tile = ll.at(next);
     
        if(tile == WALL || tile == INVISIBLE_WALL) continue;
        
      
        if(maze_solid.count(next)) {
            
            bool is_tail = (snakePos.size() > 0 && 
                          next.lin == snakePos.back().lin && 
                          next.col == snakePos.back().col);
            if(!is_tail) continue;
        }
        
       
        auto new_snake = snakePos;
        new_snake.pop_back();  
        new_snake.push_front(next);  
       
        auto new_maze_solid = maze_solid;
        new_maze_solid.erase(snakePos.back());  
        new_maze_solid.insert(next); 

        auto new_maze_passed = maze_passed;
        new_maze_passed.insert(next);

        auto new_move = move;
        new_move.push_back(next);

        auto result = backtracking_maze(new_snake, new_move, new_maze_solid, 
                                       new_maze_passed, food, height, width, ll);
        
        if(!result.empty()) {
            return result;
        }
    }
    
    return std::deque<Position>();
}