// Position.cpp, a la définition de operator==, declare dans Position.hpp
// la fonction nexiste qu'une seule fois, meme si Position.hpp est inclus dans plusieurs fichiers

#include "Position.hpp"

bool operator==(Position const& a, Position const& b) { //on utilise operateur== pour comparer les valeurs de types 
    
    if(a.x == b.x && a.y == b.y){
        return true;
    }else{
        return false;
    }
    
}