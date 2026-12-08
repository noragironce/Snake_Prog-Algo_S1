#pragma once
#include "Position.hpp"
#include <vector>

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

void moveSnake(Snake& snake);

Direction opposite(Direction current);

void changeDirection(Snake& snake, Direction newDirection);

bool snakeBitesItself(Snake const& snake);