#pragma once

enum class Direction;

struct Snake {
    std::vector<Position> body {};
    Direction direction {};
    int score {};
};