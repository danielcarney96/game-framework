#include <iostream>
#include "Player.hpp"
#include "../engine/TextureManager.hpp"

namespace Game
{
    Player::Player(
        SDL_Surface *texture,
        SDL_Rect texturePosition,
        double moveSpeed) : Engine::Entity(texture, texturePosition),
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
            SDL_FreeSurface(texture);
        }
    }

    bool Player::load(SDL_Surface *screenSurface)
    {
        texture = Engine::TextureManager::loadSurface("assets/Baren.png", screenSurface->format);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->w;
        texturePosition.h = texture->h;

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
