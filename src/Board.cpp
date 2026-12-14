#include "Board.hpp"

bool isWall(Board const& board, Position const& pos){
    
    if(pos.x <= 0 || pos.x >= board.width - 1 || pos.y <= 0 || pos.y >= board.height - 1 ){
        return true;
    }
    
    for(int wallIndex = 0; wallIndex < board.walls.size(); wallIndex++){
        if(board.walls[wallIndex] == pos){
            return true;
        }
    }
    
    return false;
    
}

bool isAvailable(Board const& board, Position const& pos){ //pour toujours avoir un chemin entre la tête du serpent et la nourriture
    
    if(isWall(board, {pos.x - 1, pos.y - 1}) || isWall(board, {pos.x, pos.y - 1}) || isWall(board, {pos.x + 1, pos.y - 1})
    || isWall(board, {pos.x - 1, pos.y})     || isWall(board, {pos.x, pos.y})     || isWall(board, {pos.x + 1, pos.y})
    || isWall(board, {pos.x - 1, pos.y + 1}) || isWall(board, {pos.x, pos.y + 1}) || isWall(board, {pos.x + 1, pos.y + 1})){
        return false;
    }
    return true;
}