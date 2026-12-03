#include <chrono>
#include <iostream>
#include <thread>

// #include "assets.hpp"

#include <terminal_ctrl.hpp>

struct Position
{
    int x {}; // colonne
    int y {}; // ligne
}; 

struct Plateau 
{
    int width {20};
    int height {10};

    void Afficher() const
    {
        // mur du haut
        std::cout << '+';
        for(int i {0}; i < width; i++)
        {
            std::cout << '=';
        }
        std::cout << '+' << std::endl;

        // murs gauche et droite
        for(int colonne { 0 }; colonne < height; colonne ++)
        {
            std::cout << '|';
            for(int ligne { 0 }; ligne < width; ligne ++)
            {
                std::cout << " ";
            }   
            std::cout << '|' << std::endl; 
        }

        // mur du bas
        std::cout << '+';
        for(int i {0}; i < width; i++)
        {
            std::cout << '=';
        }
        std::cout << '+' << std::endl;

    }
};



int main() {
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

        std::cout << "Snake template\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key { terminal_ctrl::get_key_non_blocking() }) {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE) {
                running = false;
            }
        }

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();


    // initialisation du plateau
    Plateau p {};
    p.Afficher();



}