#include "header/player.hpp"
#include <deque>

void player::set_moves(std::deque<Position> m){
    //deletar depois so um teste
    moves = m;
    
}

Position player::get_next_moves(){
    moves.push_back({3,8});
    moves.push_back({3,7});
    moves.push_back({3,6});
    Position result;
    result = moves.at(0);
    moves.pop_front();
    return result;
}