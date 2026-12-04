#pragma once 
#include "Position.hpp"

struct Board{
    int width {};
    int height {};
};

bool isWall(Board const& plateau, Position const& pos);
