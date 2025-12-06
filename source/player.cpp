#include "header/player.hpp"
#include <deque>
#include <set>

void player::set_moves(std::deque<Position> m){
    //deletar depois so um teste
    moves = m;
    
}

std::deque<Position> player::get_moves(){
    return moves;
}

void player::set_next_move(Position pos){
    moves.push_back(pos);
}

Position player::get_next_move(){

    Position result;
    result = moves.at(0);
    moves.pop_front();
    return result;
}

bool player::finds_solution(std::deque<Position> snakePos, std::deque<Position> move,std::set<Position> maze_solid, Position food){
    // moves.push_back({3,8});
    // moves.push_back({3,7});
    // moves.push_back({3,6});
    // moves.push_back({3,5});
    // moves.push_back({3,4});
    // moves.push_back({3,3});
    // moves.push_back({4,3});
    // moves.push_back({5,3});
    // moves.push_back({6,3});
    // moves.push_back({6,2});

//SNake position , Food, maze_solid e maze_solid sem o corpo da snake mas com o lugar em que a head dela passou
    std::set<Position> maze_passed = maze_solid;
    for(int i = 1; i < snakePos.size(); ++i){
    maze_passed.erase(snakePos.at(i));
    }
        backtracking_maze(snakePos,move,maze_solid,maze_passed,food);

    return false;
}

std::deque<Position> player::backtracking_maze(std::deque<Position> snakePos, std::deque<Position> move,std::set<Position> maze_solid,std::set<Position> maze_passed,Position food){
    
    if(snakePos.at(0).col == food.col && snakePos.at(0).lin == food.lin){
        return move;
    }


    for(int i = 0; i < 4; ++i){

        backtracking_maze(snakePos,move,maze_solid,maze_passed,food);
    }
}

