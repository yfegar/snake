#pragma once

struct Position
{
    int x {}; // colonne
    int y {}; // ligne
}; 

bool operator==(Position const& a, Position const& b);

struct Plateau
{
    int width {20};
    int height {10};

    void Afficher() const;
};

