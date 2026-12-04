#include "Snake.hpp"


Snake createSnake(int size, Position head, Direction direction){
    
    Snake snake1 {};
    snake1.direction = direction;
    snake1.score = 0;
    
    for (int i = 0; i < size; i++){
        
        Position segment {};

        if(direction == Direction::Up){
            segment = {head.x, head.y + i};
        }else if(direction == Direction::Down){
            segment = {head.x, head.y - i};
        }else if(direction == Direction::Left){
            segment = {head.x + i, head.y};
        }else if(direction == Direction::Right){
            segment = {head.x - i, head.y};
        }

        snake1.body.push_back(segment); //om ajoute la position dun des morceau du corps a la fin du corps 
    }
    return snake1;
}