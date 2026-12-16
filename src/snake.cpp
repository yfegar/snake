#include "snake.hpp"

Snake init_snake(Position depart, int taille)
{
    Snake snake;
    snake.direction = Direction::Forward;
    snake.score = 0;

    if (taille < 1)
    {
        taille = 1;
    }
    for (int i{0}; i < taille; i++)
    {
        snake.body.push_back({depart.x - i, depart.y});
    }
    return snake;
}

Position prochaine_position(Snake const &snake)
{
    Position head = snake.body.front();
    switch (snake.direction)
    {
    case Direction::Forward:
        ++head.x;
        break;
    case Direction::Backward:
        --head.x;
        break;
    case Direction::Up:
        --head.y;
        break;
    case Direction::Down:
        ++head.y;
        break;
    }
    return head;
}

// void avancer(Snake& snake, bool eaten)
// {
//     Position new_head {prochaine_position(snake)};

//     snake.body.push_back(new_head);

//     if (!eaten)
//     {
//         snake.body.pop_back();  
//     }
// }

bool avancer(Snake& snake, Position food)
{
    Position new_head {prochaine_position(snake)}; 

    bool eaten {new_head == food};

    snake.body.insert(snake.body.begin(), new_head);

    if (!eaten)
    {
        snake.body.pop_back();
    } else
    {
        snake.score += 1;
    }
    return eaten;
}

bool Snake::auto_collision() const
{
    for (std::size_t i{1}; i < body.size(); i++)
    {
        if (body[0] == body[i])
        {
            return true;
        }
    }
    return false;
};
