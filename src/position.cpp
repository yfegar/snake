#include "position.hpp"

// opérateur == : renvoie true si les deux cases ont la même position, false sinon
bool operator==(Position const& a, Position const& b)
{
    return a.x == b.x && a.y == b.y;
}




