#include "header/player.hpp"
#include "header/level.hpp"
#include <deque>
#include <iostream>
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <algorithm>

/**
 * @brief Changes the moves member to m
 * 
 * @param m Deque of positions to be set
 */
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
bool player::finds_solution(std::deque<Position> snakePos,std::set<Position> maze_solid, Position food, Level ll){

    std::set<Position> maze_passed;
    std::deque<Position> move;
   
    auto result = backtracking_maze(snakePos,move,maze_solid,maze_passed,food, ll);
   
    if (!result.empty()) {
        set_moves(result);
        return true;
    }

    return false;
}

/**
 * @brief Returns the path to a food
 * 
 * @param snakePos Positions of the snake
 * @param move Movimentos that are going to be returned
 * @param maze_solid Positions of the solid elements
 * @param maze_passed Positions the snake has already passed
 * @param food Food position
 * @param ll Level to be played
 * @return std::deque<Position> Path to the food 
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

/**
 * @brief Finds solution based on Breadth First Solution
 * 
 * @param snakePos Positions of the snake
 * @param maze_solid Solid elements of the maze
 * @param food Position of the food
 * @param ll Level
 * @return true If a solution is found
 * @return false otherwise
 */
bool player::finds_solution_bfs(std::deque<Position> snakePos,
    std::set<Position> maze_solid, Position food, Level ll){
    
        
    auto result = bfs_pathfind(snakePos, maze_solid, food, ll);
    
    if (!result.empty()) {
        set_moves(result);
        return true;
    }
    
    return false;
}

/**
 * @brief Returns the solution to the maze based on Breadth First Solution
 * 
 * @param snakePos Positions of the snake
 * @param maze_solid Solid elements of the maze
 * @param food Position of the food
 * @param ll Level
 * @return std::deque<Position> Path to the food 
 */
std::deque<Position> player::bfs_pathfind(std::deque<Position> snakePos,
    std::set<Position> maze_solid, Position food, Level ll) {
    
    struct State {

        Position head;

        std::deque<Position> path;

        std::deque<Position> snake;
        std::set<Position> solid;

    };
    
    std::queue<State> q;

    std::set<Position> visited;

    

    State initial;
    initial.head = snakePos.front();
    initial.snake = snakePos;

    initial.solid = maze_solid;

    
        q.push(initial);

        visited.insert(initial.head);
        
        int dirLin[4] = {1, -1, 0, 0};

        int dirCol[4] = {0, 0, 1, -1};
        
        int iterations = 0;
        int max_iterations = 10000;
        
        while(!q.empty() && iterations < max_iterations) {
            iterations++;

            State current = q.front();

            q.pop();
            
    
            if(current.head.lin == food.lin && current.head.col == food.col) {
                return current.path;
            }
            
            for(int i = 0; i < 4; ++i) {

                Position next;
                next.lin = current.head.lin + dirLin[i];

                next.col = current.head.col + dirCol[i];
                
    
                if(next.lin < 0 || next.lin >= ll.check_height()) continue;
                if(next.col < 0 || next.col >= ll.check_width()) continue;
                

                if(visited.count(next)) continue;


                
                Tile tile = ll.at(next);

                if(tile == WALL || tile == INVISIBLE_WALL) continue;
        

                if(current.solid.count(next)) {
                    bool is_tail = (current.snake.size() > 0 && 
                                next.lin == current.snake.back().lin && 
                                next.col == current.snake.back().col);

                    if(!is_tail) continue;
                }
        
                State next_state;
                next_state.head = next;

                next_state.path = current.path;
                next_state.path.push_back(next);
                
        
                next_state.snake = current.snake;
                next_state.snake.pop_back();
                next_state.snake.push_front(next);
            
            next_state.solid = current.solid;
            next_state.solid.erase(current.snake.back());
            next_state.solid.insert(next);
            
            visited.insert(next);
            q.push(next_state);
        }
    }
    
    return std::deque<Position>();
}