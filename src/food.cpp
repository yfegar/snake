#include <random>
#include "food.hpp"

Position spawn_food(Plateau plateau, Snake snake)
{
    bool pos_occupee;
    Position food;

    do
    {
        food.x = rand() % (plateau.width - 2) + 1;
        food.y = rand() % (plateau.height - 2) + 1;

        pos_occupee = false;

        for (int i {0}; i < snake.body.size(); i++)
        {
            if (snake.body[i] == food)
            {
                pos_occupee = true;
            }
        }
    } while (pos_occupee);

    return food;
}
