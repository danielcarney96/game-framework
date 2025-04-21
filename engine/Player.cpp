#include "Player.hpp"
#include <iostream>

namespace Engine
{
    Player::Player(double x, double y) : x(x), y(y), velocity(50), velocity_x(0), velocity_y(0), texture(nullptr)
    {
    }

    void Player::handleEvent(SDL_Event &e)
    {
        if (e.type == SDL_KEYDOWN && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
                velocity_y = -velocity;
                break;
            case SDLK_DOWN:
                velocity_y = velocity;
                break;
            case SDLK_LEFT:
                velocity_x = -velocity;
                break;
            case SDLK_RIGHT:
                velocity_x = velocity;
                break;
            }
        }
        else if (e.type == SDL_KEYUP && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
            case SDLK_DOWN:
                velocity_y = 0;
                break;
            case SDLK_LEFT:
            case SDLK_RIGHT:
                velocity_x = 0;
                break;
            }
        }
    }

    void Player::update(float deltaTime)
    {
        x += velocity_x * deltaTime;
        y += velocity_y * deltaTime;
    }

    void Player::render(SDL_Renderer *renderer)
    {
        SDL_Rect rect = {static_cast<int>(x), static_cast<int>(y), 50, 50};
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &rect);
    }

    double Player::getX() const
    {
        return x;
    }

    double Player::getY() const
    {
        return y;
    }

    void Player::setVelocityX(double velocity)
    {
        velocity_x = velocity;
    }

    void Player::setVelocityY(double velocity)
    {
        velocity_y = velocity;
    }
}
