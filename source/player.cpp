#include "header/player.hpp"
#include "header/level.hpp"
#include <deque>
#include <iostream>
#include <set>
#include <algorithm>

void player::set_moves(std::deque<Position> m){
    moves = m;
}

/**
 * @brief Returns the deque with the moves
 */

std::deque<Position> player::get_moves(){
    return moves;
}

/**
 * @brief Pushes back a position
 * 
 * @param pos Position (lin,col) to be placed in deque
 */
void player::set_next_move(Position pos){
    moves.push_back(pos);
}


/**
 * @brief Returns the position o front and removes it
 * 
 * @return Position 
 */
Position player::get_next_move(){
    Position result = moves.front();
    moves.pop_front();
    return result;
}

/**
 * @brief Finds a solution
 * 
 * @param snakePos Positions of the snakes 
 * @param maze_solid Positions of the solid elements of the maze
 * @param food Food current position
 * @param lv Level to be played
 * @return true if there is a solution
 * @return false if there isn't
 */
bool player::finds_solution(std::deque<Position> snakePos,std::set<Position> maze_solid, Position food, Level lv){

    std::set<Position> maze_passed;
    std::deque<Position> move;
    
    auto result = backtracking_maze(snakePos,move,maze_solid,maze_passed,food, lv);

    if (!result.empty()) {
        set_moves(result);
        return true;
    }

    return false;
}

/**
 * @brief 
 * 
 * @param snakePos Positions of the snake
 * @param move Nem ideia tbm loool
 * @param maze_solid Positions of the solid elements
 * @param maze_passed Sei la lol
 * @param food Food position
 * @param ll Level to be played
 * @return std::deque<Position> Deque com os movimentos 
 */
std::deque<Position> player::backtracking_maze(std::deque<Position> snakePos,
    std::deque<Position> move, std::set<Position> maze_solid, 
    std::set<Position> maze_passed, Position food, Level ll) {
    
    Position head = snakePos.front();
    
    if(head.lin == food.lin && head.col == food.col) {
        return move;
    }
    
    struct Direction {
        int lin, col;
        int distance;
    };
    
    Direction dirs[4] = {
        {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}
    };
    
    for(int i = 0; i < 4; ++i) {
        Position next;
        next.lin = head.lin + dirs[i].lin;
        next.col = head.col + dirs[i].col;
        dirs[i].distance = abs(next.lin - food.lin) + abs(next.col - food.col);
    }
    

    std::sort(dirs, dirs + 4, [](const Direction& a, const Direction& b) {
        return a.distance < b.distance;
    });

    for(int i = 0; i < 4; ++i) {
        Position next;
        next.lin = head.lin + dirs[i].lin;
        next.col = head.col + dirs[i].col;
        
        if(next.lin < 0 || next.lin >= ll.check_height()) continue;
        if(next.col < 0 || next.col >= ll.check_width()) continue;
        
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
        
      
        auto new_maze_passed = maze_passed;
        new_maze_passed.insert(next);

        auto new_move = move;
        new_move.push_back(next);
        
        auto result = backtracking_maze(new_snake, new_move, maze_solid, 
                                       new_maze_passed, food, ll);
        
        if(!result.empty()) {
            return result;
        }
    }
    
    return std::deque<Position>();
}