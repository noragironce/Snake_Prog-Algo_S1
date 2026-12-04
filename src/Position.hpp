// Position.hpp car cest une structure simple avec 2 entiers et une comparaison
// elle liste les différentes déclarations des fonctions afin de pouvoir les utiliser dans plusieurs fichiers. 

#pragma once // garantit que le contenu du fichier sera inclus une seule fois dans la compilation 

struct Position{
    int x {};
    int y {};
};

bool operator==(Position const& a, Position const& b); //declaration de la fonction

