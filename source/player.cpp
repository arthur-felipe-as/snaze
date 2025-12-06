#include "header/player.hpp"
#include <deque>
#include <iostream>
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

bool player::finds_solution(std::deque<Position> snakePos, std::deque<Position> move,std::set<Position> maze_solid, Position food,int height,int witdh){

    std::set<Position> maze_passed;

    bool found = false;
    int au = snakePos.front().lin;
    snakePos.front().lin = snakePos.front().col;
    snakePos.front().col = au;

    auto result = backtracking_maze(snakePos,move,maze_solid,maze_passed,food,height,witdh);

    if (!result.empty()) {
        set_moves(result);
         for(int e =0; e < moves.size(); e++){
          std::cout  << moves.at(e).lin << " " << moves.at(e).col << "\n";
        }
        return true;
    }

    return false;
}
std::deque<Position> player::backtracking_maze(std::deque<Position> snakePos,
    std::deque<Position> move, std::set<Position> maze_solid, std::set<Position> maze_passed,
    Position food, int height, int width) {
    
    Position head = snakePos.front();
    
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
        
        // Verificação de limites
        if(next.lin < 0 || next.lin >= height) continue;
        if(next.col < 0 || next.col >= width) continue;
        
        // Verifica se é uma parede
        if(maze_solid.count(next)) continue;
        
        // Verifica se já passou por essa posição
        if(maze_passed.count(next)) continue;
        
        // Verifica colisão com o corpo da cobra
        bool collision = false;
        for(size_t j = 0; j < snakePos.size() - 1; ++j) {
            if(snakePos[j].lin == next.lin && snakePos[j].col == next.col) {
                collision = true;
                break;
            }
        }
        if(collision) continue;

        // Prepara novo estado
        auto new_snake = snakePos;
        new_snake.pop_back();
        new_snake.push_front(next);

        auto new_maze_passed = maze_passed;
        new_maze_passed.insert(next);

        auto new_move = move;
        
        // TROCA AQUI: Adiciona no caminho com valores invertidos
        Position next_swapped;
        next_swapped.lin = next.col;  // TROCA
        next_swapped.col = next.lin;  // TROCA
        new_move.push_back(next_swapped);

        // Chamada recursiva
        auto result = backtracking_maze(new_snake, new_move, maze_solid, 
                                       new_maze_passed, food, height, width);
        
        if(!result.empty()) {
            Position last = result.back();
            // VERIFICA COM VALORES TROCADOS TAMBÉM
            if(last.col == food.lin && last.lin == food.col) {
                return result;
            }
        }
    }
    
    return std::deque<Position>();
}