#include <chrono>
#include <iostream>
#include <thread>
#include <terminal_ctrl.hpp>

#include "plateau.hpp"
#include "position.hpp"
#include "snake.hpp"


void Draw(Plateau const& plateau, Snake const& snake)
{    
    // à compléter
    for (int y {0}; y < plateau.height; y++)
    {
        for (int x {0}; x < plateau.width; x++)
        {
            Position p {x,y};
            if (plateau.est_un_mur(p))
            {
                std::cout << '#';
            } else if (p == snake.body.front())
            {
                std::cout << 'O';
            } else // rajouter corps du snake et nourriture
            {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }
}

int choisir_grille() 
{
    int taille_grille {0};
    std::cout << "Bienvenue dans le jeu du Snake\n"
    << "Choisissez la taille du plateau : \n" 
    << "1. Petit (15x15)\n"
    << "2. Moyen (20x20)\n"
    << "3. Grand (30x20)\n";
    std::cin >> taille_grille;
    return taille_grille;

    // if (taille_grille == 1)
    // {
    //     return Plateau(15,15);
    // } else if (taille_grille == 2)
    // {
    //     return Plateau(20,20);
    // } else if (taille_grille == 3)
    // {
    //     return Plateau(30,20);
    // }   
}

int main() {

    int choix_grille {choisir_grille()};
    Plateau plateau;
    if (choix_grille == 1)
    {
        plateau = {15,15};
    } else if (choix_grille == 2)
    {
        plateau = {20,20};
    } else 
    {
        plateau = {30,20};
    };
    
    Snake snake {init_snake({plateau.width / 2, plateau.height / 2}, 3)};
    Draw(plateau, snake);

    // Active le mode "raw" du terminal sous Linux et MacOS pour lire les touches sans appuyer sur Entrée. Sous Windows, ne fait rien car _getch() lit déjà les touches directement
    // Ce mode raw est automatiquement désactivé à la fin du programme
    terminal_ctrl::RawModeGuard raw_mode {};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};
    bool perdu {false};

    while (running && !perdu) {
        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
        }

        Draw(plateau, snake);
        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

}