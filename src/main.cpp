#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Position.hpp"
#include "Snake.hpp"
#include "Board.hpp"

void draw(Board const& board, Snake const& snake, Position const& food){

    for (int y = 0; y < board.height; y++){
        for(int x = 0; x < board.width; x++){
            Position position{x,y};

            if(isWall(board,position)){
                std::cout<<"#";
            }else if(snake.body[0] == position){
                std::cout<<"O";
            }else if(food == position){
                std::cout<<".";
            }else if(isOnSnake(snake, position)){
                std::cout<<"o";
            }else{
                std::cout<<" ";
            }
        }
        std::cout<<std::endl;
    }
}




int main() {

    Board board{15,12};
    Snake snake = createSnake(5, {6, 6}, Direction::Right);
    Position food = spawnFood(board, snake);


    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};

    while (running) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);
        
        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }else if (*key == terminal_ctrl::KeyCode::KEY_UP){
                changeDirection(snake, Direction::Up);
            }else if (*key == terminal_ctrl::KeyCode::KEY_DOWN){
                changeDirection(snake, Direction::Down);
            }else if (*key == terminal_ctrl::KeyCode::KEY_LEFT){
                changeDirection(snake, Direction::Left);
            }else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT){
                changeDirection(snake, Direction::Right);
            }
        }
        
        bool eats {false};
        if (nextPosition(snake.body[0], snake.direction) == food){
            eats = true;
        }

        moveSnake(snake, eats); 

        if(eats){
            snake.score++;
            food = spawnFood(board, snake);
        }

        draw(board,snake,food);

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

}

