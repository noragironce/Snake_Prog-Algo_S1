#include "Snake.hpp"
#include "random.hpp" //fourni pour le workshop de Jules Fouchy, pour le random_int


Snake createSnake(int size, Position const& head, Direction direction){
    
    Snake snake {};
    snake.direction = direction;
    snake.score = 0;
    
    for (int segmentIndex = 0; segmentIndex < size; segmentIndex++){
        
        Position segment {};

        if(direction == Direction::Up){
            segment = {head.x, head.y + segmentIndex};
        }else if(direction == Direction::Down){
            segment = {head.x, head.y - segmentIndex};
        }else if(direction == Direction::Left){
            segment = {head.x + segmentIndex, head.y};
        }else if(direction == Direction::Right){
            segment = {head.x - segmentIndex, head.y};
        }

        snake.body.push_back(segment); //om ajoute la position dun des morceau du corps a la fin du corps 
    }
    return snake;
}

Position nextPosition(Position current, Direction direction){
    
    if(direction == Direction::Up){
        current.y = current.y - 1;
    }else if(direction == Direction::Down){
        current.y = current.y + 1;
    }else if(direction == Direction::Left){
        current.x = current.x - 1;
    }else if(direction == Direction::Right){
        current.x = current.x + 1;
    }
    return current;

}

void moveSnake(Snake& snake, bool grow){ //on modifie loriginal
    
    Position newHead = nextPosition(snake.body[0],snake.direction);
    snake.body.insert(snake.body.begin(), newHead); //pas dans le cours (cppreference)ajoute la tete au debut du tableau (vector)

    if(!grow){
        snake.body.pop_back();
    }

}

Direction opposite(Direction current){
   
    if(current == Direction::Right){
        return Direction::Left;
    }else if(current == Direction::Left){
        return Direction::Right;
    }else if(current == Direction::Down){
        return Direction::Up;
    }else{
        return Direction::Down;
    }

}

void changeDirection(Snake& snake, Direction newDirection){
    
    if(newDirection != opposite(snake.direction)){
        snake.direction = newDirection;
    }

}

bool snakeBitesItself(Snake const& snake){

    for(int segmentIndex = 1; segmentIndex < snake.body.size(); segmentIndex++){
        if(snake.body[0] == snake.body[segmentIndex]){
            return true;
        }
    }
    return false;
    
}

bool isOnSnake(Snake const& snake, Position const& position){
    
    for(int segmentIndex = 0; segmentIndex < snake.body.size(); segmentIndex++){
        if(snake.body[segmentIndex] == position){
            return true;
        }
    }
    return false;

}

Position spawnFood(Board const& board, Snake const& snake){
   
    Position food {random_int(1, board.width - 1), random_int(1, board.height - 1)};

    while (isOnSnake(snake, food) || isWall(board, food)) {
        food = {random_int(1, board.width - 1), random_int(1, board.height - 1)};
    }
    return food;

}



void spawnWalls(Board& board, Snake const& snake, int nbWalls){
    
    for(int wallIndex = 0; wallIndex < nbWalls; wallIndex++){
        
        Position wall {random_int(1, board.width - 1), random_int(1, board.height - 1)};
        
        while (isOnSnake(snake, wall) || wall.y == snake.body[0].y || !isAvailable(board,wall)){ // wall.y == snake.body[0].y, met aucun mur sur la ligne de depart du serpent pour reduire la difficulte 
            wall = {random_int(1, board.width - 1), random_int(1, board.height - 1)};
        }
        
        board.walls.push_back(wall);
    }
}



