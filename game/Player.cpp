#include <iostream>
#include "Player.hpp"
#include "../engine/Texture.hpp"

namespace Game
{
    Player::Player(
        SDL_Rect texturePosition,
        double moveSpeed) : Engine::Entity(texturePosition),
                            moveSpeed(moveSpeed),
                            velocityX(0),
                            velocityY(0)
    {
        positionX = static_cast<float>(texturePosition.x);
        positionY = static_cast<float>(texturePosition.y);
    }

    Player::~Player()
    {
        if (texture)
        {
            delete texture;
        }
    }

    bool Player::load(Engine::Renderer *renderer)
    {
        texture = new Engine::Texture("assets/Baren.png", renderer);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->getWidth();
        texturePosition.h = texture->getHeight();

        return true;
    }

    void Player::handleEvent(SDL_Event &e)
    {
        if (e.type == SDL_KEYDOWN && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
                velocityY = -moveSpeed;
                break;
            case SDLK_DOWN:
                velocityY = moveSpeed;
                break;
            case SDLK_LEFT:
                velocityX = -moveSpeed;
                break;
            case SDLK_RIGHT:
                velocityX = moveSpeed;
                break;
            }
        }
        else if (e.type == SDL_KEYUP && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
            case SDLK_DOWN:
                velocityY = 0;
                break;
            case SDLK_LEFT:
            case SDLK_RIGHT:
                velocityX = 0;
                break;
            }
        }
    }

    void Player::update(float deltaTime)
    {
        positionX += velocityX * deltaTime;
        positionY += velocityY * deltaTime;

        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    double Player::getX()
    {
        return positionX;
    }

    double Player::getY()
    {
        return positionY;
    }
}
