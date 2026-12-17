#include "plateau.hpp"

bool Plateau::est_un_mur(Position position) const
{
    return position.x <= 0 || position.x >= width - 1 || position.y <= 0 || position.y >= height - 1;
}