#include <chrono>
#include <iostream>
#include <thread>
#include <random>
#include <terminal_ctrl.hpp>

#include "plateau.hpp"
#include "position.hpp"
#include "snake.hpp"
#include "food.hpp"

void Draw(Plateau const &plateau, Snake const &snake, Position food)
{
    for (int y {0}; y < plateau.height; y++)
    {
        for (int x {0}; x < plateau.width; x++)
        {
            Position p{x, y};
            if (plateau.est_un_mur(p))
            {
                std::cout << '#';
            }
            else if (p == food)
            {
                std::cout << '.';
            }
            else
            {
                bool is_snake{false};
                for (int i {0}; i < snake.body.size(); i++)
                {
                    if (snake.body[i] == p)
                    {
                        is_snake = true;
                    }
                }
                if (is_snake && p == snake.body.front())
                {
                    std::cout << 'O';
                }
                else if (is_snake && p != snake.body.front())
                {
                    std::cout << 'o';
                }
                else
                {
                    std::cout << ' ';
                }
            }
        }
        std::cout << '\n';
    }
}

// Choix de la taille de la grille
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
}

// Amélioration : Choix des commandes
int choisir_commandes()
{
    int commandes_choisies {};
    std::cout << "Choisissez vos commandes : \n"
              << "1. Flèches directionnelles\n"
              << "2. Touches ZQSD\n";

    std::cin >> commandes_choisies;

    return commandes_choisies;
}

int main()
{

    // Initialisation du plateau en fonction du choix du joueur
    int choix_grille {choisir_grille()};
    Plateau plateau;
    if (choix_grille == 1)
    {
        plateau = {15, 15};
    }
    else if (choix_grille == 2)
    {
        plateau = {20, 20};
    }
    else
    {
        plateau = {30, 20};
    };

    int choix_commandes {choisir_commandes()};

    // Initialisation du snake et de la première nourriture
    Snake snake {init_snake({plateau.width / 2, plateau.height / 2}, 3)};
    Position food {spawn_food(plateau, snake)};

    terminal_ctrl::RawModeGuard raw_mode{};
    terminal_ctrl::save_default_attributes();

    // Cache le curseur pour éviter les clignotements pendant le redessin.
    terminal_ctrl::set_cursor_visibility(false);

    bool running {true};
    bool perdu {false};

    while (running && !perdu)
    {

        // Efface l'écran et replace le curseur en haut à gauche
        terminal_ctrl::clear_screen();
        terminal_ctrl::set_cursor_position(1, 1);

        std::cout << "SNAKE\n";
        std::cout << "Appuyez sur Echap pour quitter\n";

        // Vide toutes les touches en attente sans bloquer la boucle de jeu
        while (std::optional<terminal_ctrl::KeyCode> const key{terminal_ctrl::get_key_non_blocking()})
        {
            if (*key == terminal_ctrl::KeyCode::KEY_ESCAPE)
            {
                running = false;
            }

            // si je joueur choisit les flèches directionnelles
            else if (choix_commandes == 1)
            {
                if (*key == terminal_ctrl::KeyCode::KEY_RIGHT)
                {
                    snake.direction = Direction::Forward;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_LEFT)
                {
                    snake.direction = Direction::Backward;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_UP)
                {
                    snake.direction = Direction::Up;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_DOWN)
                {
                    snake.direction = Direction::Down;
                }
            }
            // si je joueur choisit les touches ZQSD
            else if (choix_commandes == 2)
            {
                if (*key == terminal_ctrl::KeyCode::KEY_D || *key == static_cast<terminal_ctrl::KeyCode>('d'))
                {
                    snake.direction = Direction::Forward;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_Q || *key == static_cast<terminal_ctrl::KeyCode>('q'))
                {
                    snake.direction = Direction::Backward;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_Z || *key == static_cast<terminal_ctrl::KeyCode>('z'))
                {
                    snake.direction = Direction::Up;
                }
                else if (*key == terminal_ctrl::KeyCode::KEY_S || *key == static_cast<terminal_ctrl::KeyCode>('s'))
                {
                    snake.direction = Direction::Down;
                }
            }
        }

        // Échec = collision avec un mur ou auto-collision
        if (plateau.est_un_mur(prochaine_position(snake)))
        {
            running = false;
            perdu = true;
        }
        else if (snake.auto_collision())
        {
            running = false;
            perdu = true;
        }
        else
        {
            bool eaten{avancer(snake, food)};
            if (eaten)
            {
                food = spawn_food(plateau, snake);
            }
        }

        Draw(plateau, snake, food);

        // Simule une frame avec une pause: ajustez la durée pour changer la vitesse du jeu
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }

    terminal_ctrl::restore_default_attributes();
    // Restaure le curseur et efface l'écran avant de quitter
    terminal_ctrl::set_cursor_visibility(true);
    terminal_ctrl::clear_screen();

    if (perdu)
    {
        std::cout << "Game over..." << std::endl;
    }
    else
    {
        std::cout << "Partie terminée !" << std::endl;
    }
    std::cout << "Votre score : " << snake.score << std::endl;
    return 0;
}