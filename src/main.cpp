#include <chrono>
#include <iostream>
#include <thread>

#include <terminal_ctrl.hpp>

#include "Position.hpp"
#include "Snake.hpp"
#include "Board.hpp"

enum class Controls { 
    Arrows,
    ZQSD, //azerty
    WASD, //qwerty
};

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

Board chooseBoard(){
    
    std::cout<<"Choisissez la taille du plateau :"<<std::endl;
    std::cout<<"1 : Petit (15x15)"<< std::endl;
    std::cout<<"2 : Moyen (20x20)"<< std::endl;
    std::cout<<"3 : Grand (30x20)"<< std::endl;

    int choice {};
    
    std::cin>>choice;

    while(std::cin.fail() || 3 < choice || choice < 1) {
        
        std::cin.clear();
        std::cin.ignore(255,'\n');
        std::cout<<"Choix invalide. Entrez 1, 2 ou 3 :"<<std::endl;
        std::cin>>choice;

    }

    if(choice == 1){
        return Board{15,15};
    }else if(choice == 2){
        return Board{20,20};
    }else {
        return Board{30,20};
    }
    
}

Controls chooseControls(){
    std::cout<<"Choisissez les touches :"<<std::endl;
    std::cout<<"1 : Flèches"<< std::endl;
    std::cout<<"2 : ZQSD (azerty)"<< std::endl;
    std::cout<<"3 : WASD (qwerty)"<< std::endl;

    int choice {};
    
    std::cin>>choice;

    while(std::cin.fail() || 3 < choice || choice < 1) {
        
        std::cin.clear();
        std::cin.ignore(255,'\n');
        std::cout<<"Choix invalide. Entrez 1, 2 ou 3 :"<<std::endl;
        std::cin>>choice;

    }
    
    if(choice == 1){
        return Controls::Arrows;
    }else if (choice == 2){
        return Controls::ZQSD;
    }else{
        return Controls::WASD;
    }

}

int chooseLevel(){ // renvoie directement le nombre de mur
    std::cout<<"Choisissez le niveau de difficulté :"<<std::endl;
    std::cout<<"1 : Facile(0 mur)"<< std::endl;
    std::cout<<"2 : Moyen (4 murs)"<< std::endl;
    std::cout<<"3 : Difficile (8 murs)"<< std::endl;
    std::cout<<"4 : Expert (16 murs)"<< std::endl;

    int choice {};
    
    std::cin>>choice;

    while(std::cin.fail() || 4 < choice || choice < 1) {
        
        std::cin.clear();
        std::cin.ignore(255,'\n');
        std::cout<<"Choix invalide. Entrez 1, 2, 3 ou 4 :"<<std::endl;
        std::cin>>choice;

    }
    
    if(choice == 1){
        return 0;
    }else if(choice == 2){
        return 4;
    }else if(choice == 3){
        return 8;
    }else{
        return 16;
    }

}
    



int main() {
    Board board = chooseBoard();
    Snake snake = createSnake(3, {board.width/2, board.height/2}, Direction::Right);
    
    int nbWalls = chooseLevel();
    spawnWalls(board,snake,nbWalls); //avant la nourriture 
    
    Position food = spawnFood(board, snake);
    Controls controls = chooseControls();
    


    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    unsigned int terminalWidth {};
    unsigned int terminalHeight {};
    terminal_ctrl::get_terminal_size(terminalWidth, terminalHeight);

    while (terminalHeight < board.height + 1 || terminalWidth < board.width) { //si le terminal est trop petit
        
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);
        std::cout << "Terminal trop petit pour ce plateau." << std::endl;
        std::cout << "Agrandissez la fenêtre puis appuyez sur une touche." << std::endl;

        terminal_ctrl::get_key_blocking();                                
        terminal_ctrl::get_terminal_size(terminalWidth, terminalHeight);  
    }


    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    //se place au bon endroit pour afficher le plateau
    terminal_ctrl::clear_screen();
    terminal_ctrl::set_cursor_position(1, 1);

    draw(board,snake,food);
 
    bool running {true};
    bool won {false};


    while (running) {
        
        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }else if (controls == Controls::Arrows){
                if (*key == terminal_ctrl::KeyCode::KEY_UP){
                    changeDirection(snake, Direction::Up);
                }else if (*key == terminal_ctrl::KeyCode::KEY_DOWN){
                    changeDirection(snake, Direction::Down);
                }else if (*key == terminal_ctrl::KeyCode::KEY_LEFT){
                    changeDirection(snake, Direction::Left);
                }else if (*key == terminal_ctrl::KeyCode::KEY_RIGHT){
                    changeDirection(snake, Direction::Right);
                }
            }else if (controls == Controls::ZQSD) {
                if (*key == terminal_ctrl::KeyCode::KEY_z || *key == terminal_ctrl::KeyCode::KEY_Z){
                    changeDirection(snake, Direction::Up);
                }else if (*key == terminal_ctrl::KeyCode::KEY_s || *key == terminal_ctrl::KeyCode::KEY_S){
                    changeDirection(snake, Direction::Down);
                }else if (*key == terminal_ctrl::KeyCode::KEY_q || *key == terminal_ctrl::KeyCode::KEY_Q){
                    changeDirection(snake, Direction::Left);
                }else if (*key == terminal_ctrl::KeyCode::KEY_d || *key == terminal_ctrl::KeyCode::KEY_D){
                    changeDirection(snake, Direction::Right);
                }
            }else if (controls == Controls::WASD) {
                if (*key == terminal_ctrl::KeyCode::KEY_w || *key == terminal_ctrl::KeyCode::KEY_W){
                    changeDirection(snake, Direction::Up);
                }else if (*key == terminal_ctrl::KeyCode::KEY_s || *key == terminal_ctrl::KeyCode::KEY_S){
                    changeDirection(snake, Direction::Down);
                }else if (*key == terminal_ctrl::KeyCode::KEY_a || *key == terminal_ctrl::KeyCode::KEY_A){
                    changeDirection(snake, Direction::Left);
                }else if (*key == terminal_ctrl::KeyCode::KEY_d || *key == terminal_ctrl::KeyCode::KEY_D){
                    changeDirection(snake, Direction::Right);  
                }   
            }   
        }

        Position oldHead {snake.body[0]};
        Position oldTail {snake.body.back()};
        
        bool eats {false};

        if (nextPosition(snake.body[0], snake.direction) == food){
            eats = true;
        }

        moveSnake(snake, eats); 

        if(isWall(board,snake.body[0]) || snakeBitesItself(snake)){ //verif puis dessine
            running = false;
            break;
        }

        if(!eats){
            
            terminal_ctrl::set_cursor_position(oldTail.x + 1, oldTail.y + 1); //redessine 
            std::cout << " ";
        
        }

        terminal_ctrl::set_cursor_position(oldHead.x + 1, oldHead.y + 1);
        std::cout << "o";

        terminal_ctrl::set_cursor_position(snake.body[0].x + 1, snake.body[0].y + 1);
        std::cout << "O";
        

        if(eats){
            snake.score++;
                if(snake.body.size() == (board.width - 2)*(board.height - 2) - board.walls.size()){ //cas d'erreur - murs internes 
                    won = true;
                    running = false;
                    break; 
                }
            food = spawnFood(board, snake);
            terminal_ctrl::set_cursor_position(food.x + 1, food.y + 1);
            std::cout << ".";
        }

        std::cout << std::flush; //plus de clignotement dans le terminal MacOs

        // // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    if(won == true){
        std::cout<<"Bravo, vous avez gagné ! Score : "<<snake.score<<std::endl;
    }else{
        std::cout<<"Game over ! Score : "<<snake.score<<std::endl;
    }
    std::cout<<"Appuyez sur une touche pour quitter"<<std::endl;
    terminal_ctrl::get_key_blocking(); //met le programme en pause jusqua qu'une touche soit appuyee
}

