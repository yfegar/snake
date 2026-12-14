#include "snake.hpp"

Snake init_snake(Position depart, int taille) {
    Snake snake;
    snake.direction = Direction::Forward;
    snake.score = 0;

    if (taille < 1)
    {
        taille = 1;
    }
    for (int i {0}; i < taille; i++)
    {
        snake.body.push_back({depart.x - i, depart.y});
    }
  
    return snake;
    }

Position prochaine_position(Snake const& snake)
{
    Position head = snake.body.front();
    switch (snake.direction)
    {
        case Direction::Forward :
            ++head.x;
            break;
        case Direction::Backward :
            --head.x;
            break;
        case Direction::Up :
            --head.y;
            break;
        case Direction::Down :
            ++head.y;
            break;
    }
    return head;
}

void Snake::avancer(bool grandir)
{
    body.insert(body.begin(), prochaine_position(*this));
    if (!grandir) 
    {
        body.pop_back();
    }
};


bool Snake::collision () const
{
    for (std::size_t i {1}; i < body.size(); i++)
    {
        if (body[0] == body[i])
        {
            return true;
        } 
    }
    return false;
};

void Snake::change_direction(Direction new_direction)
{
    // pour pas faire demi-tour directement
    if (direction == Direction::Forward && new_direction == Direction::Backward) {
        return;
    };
    if (direction == Direction::Backward && new_direction == Direction::Forward) {
        return;
    };
    if (direction == Direction::Up && new_direction == Direction::Down) {
        return;
    };
    if (direction == Direction::Down && new_direction == Direction::Up) {
        return;
    };
    direction == new_direction;
};


