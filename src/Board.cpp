#include "Board.hpp"

bool isWall(Board const& board, Position const& pos){
    
    if(pos.x <= 0 || pos.x >= board.width - 1 || pos.y <= 0 || pos.y >= board.height - 1 ){
        return true;
    }else{
        return false;
    }
    
}