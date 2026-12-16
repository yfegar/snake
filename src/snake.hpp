#pragma once
#include <vector>
#include "position.hpp"

// directions du serpent 
//           Up
// Backward      Forward
//          Down

enum class Direction {
    Forward, 
    Backward, 
    Up, 
    Down,
};

struct Snake {
    std::vector<Position> body; 
    Direction direction {Direction::Forward};
    int score {};

    bool auto_collision() const;
};

bool avancer(Snake& snake, Position food);
Snake init_snake(Position depart, int taille);
Position prochaine_position(Snake const& snake);