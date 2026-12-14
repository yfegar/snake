#pragma once

struct Position
{
    int x {}; // colonne
    int y {}; // ligne
}; 

bool operator==(Position const& a, Position const& b);


