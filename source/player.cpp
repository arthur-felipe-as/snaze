#include "header/player.hpp"
#include "header/level.hpp"
#include <deque>
#include <iostream>
#include <set>


void player::set_moves(std::deque<Position> m){
    //deletar depois so um teste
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

    Position result;
    result = moves.front();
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

    bool found = false;
    int au = snakePos.front().lin;
    snakePos.front().lin = snakePos.front().col;
    snakePos.front().col = au;

    std::deque<Position> move;
    
    auto result = backtracking_maze(snakePos,move,maze_solid,maze_passed,food, lv);

    if (!result.empty()) {
        set_moves(result);
         for(int e =0; e < moves.size(); e++){
          std::cout  << moves.at(e).lin << " " << moves.at(e).col << "\n";
        }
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
    std::deque<Position> move, std::set<Position> maze_solid, std::set<Position> maze_passed,
    Position food, Level ll) {
    
    Position head = snakePos.front();
    Level llv = ll;
    // Caso base: encontrou a comida
    if(head.lin == food.lin && head.col == food.col) {
        return move;
    }
 
    int dirLin[4] = {1, -1, 0, 0};
    int dirCol[4] = {0, 0, 1, -1};

    for(int i = 0; i < 4; ++i) {
        Position next;
        next.lin = head.lin + dirLin[i];
        next.col = head.col + dirCol[i];
        
        
        if(next.lin < 0 || next.lin >= ll.check_height()) continue;

        if(next.col < 0 || next.col >= ll.check_width()) continue;
        Position p;
        p = next;
        if(!(llv.at(p) == BLANK || llv.at(p) == FOOD || ll.at(p) == SPAWN))continue;

   
        if(maze_passed.count(next)) continue;
        
   


 
        auto new_snake = snakePos;
        new_snake.pop_back();
        new_snake.push_front(next);

        auto new_maze_passed = maze_passed;
        new_maze_passed.insert(next);

        auto new_move = move;
        
     
        Position next_swapped;
        next_swapped.lin = next.col;  
        next_swapped.col = next.lin;  
        new_move.push_back(next_swapped);

        auto result = backtracking_maze(new_snake, new_move, maze_solid, 
                                       new_maze_passed, food, ll);
        
        if(!result.empty()) {
            Position last = result.back();
            if(last.col == food.lin && last.lin == food.col) {
                return result;
            }
        }
    }
    
    return std::deque<Position>();
}