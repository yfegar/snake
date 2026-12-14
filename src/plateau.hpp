#pragma once
#include "position.hpp"

struct Plateau {
    int width {};
    int height {};

    bool est_un_mur(Position position) const;
};