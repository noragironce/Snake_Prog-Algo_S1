#pragma once 
#include "Position.hpp"

struct Plateau{
    int largeur;
    int hauteur;
};

bool estUnMur(Plateau const& plateau, Position const& pos);
