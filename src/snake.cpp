#include "snake.hpp"
#include "utils.hpp"
#include <iostream>
#include <vector>

enum class Direction {
    Forward, 
    Backward, 
    Up, 
    Down,
};

struct Snake {
    std::vector<Position> body {};
    Direction direction {};
    int score {};
};