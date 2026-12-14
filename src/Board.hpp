#pragma once 
#include "Position.hpp"
#include <vector>

struct Board{
    int width {};
    int height {};
    std::vector<Position> walls{}; //les murs internes
};

bool isWall(Board const& board, Position const& pos);

bool isAvailable(Board const& board, Position const& pos);
