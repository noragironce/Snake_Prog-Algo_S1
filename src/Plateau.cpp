#include "Plateau.hpp"

bool estUnMur(Plateau const& plateau, Position const& pos){
    if(pos.x <= 0 || pos.x >= plateau.largeur - 1 || pos.y <= 0 || pos.y >= plateau.hauteur - 1 ){
        return true;
    }else{
        return false;
    }
}