#pragma once
#include "Position.hpp"
#include <vector>
#include "Board.hpp"

enum class Direction {
    Up,
    Down,
    Left,
    Right,
};

struct Snake{
    std::vector<Position> body {};
    Direction direction {};
    int score {};
};

Snake createSnake(int size, Position const& head, Direction direction);

Position nextPosition(Position current, Direction direction);

void moveSnake(Snake& snake, bool grow);

Direction opposite(Direction current);

void changeDirection(Snake& snake, Direction newDirection);

bool snakeBitesItself(Snake const& snake);

bool isOnSnake(Snake const& snake, Position const& position);

Position spawnFood(Board const& board, Snake const& snake);

void spawnWalls(Board& board, Snake const& snake, int nbWalls);