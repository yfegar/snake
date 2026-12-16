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

// bool eat(Snake snake, Position food)
// {
//     // Snake mange une nourriture 
//     bool eaten {food == prochaine_position(snake)};

//     if (eaten)
//     {
//         snake.score += 1;
//         return true;
//     }
//     return false;
// };