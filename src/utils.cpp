#include "utils.hpp"
#include <iostream>

struct Position
{
    int x {}; // colonne
    int y {}; // ligne
}; 

// opérateur == : renvoie true si les deux cases ont la même position, false sinon
bool operator==(Position const& a, Position const& b)
{
    return a.x == b.x && a.y == b.y;
}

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
            std::cout << '-';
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
            std::cout << '-';
        }
        std::cout << '+' << std::endl;
    }
};
