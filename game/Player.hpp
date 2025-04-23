#pragma once

#include <SDL.h>
#include "../engine/Entity.hpp"

namespace Game
{
    class Player : public Engine::Entity
    {
    public:
        Player(SDL_Surface *texture, SDL_Rect texturePosition, double moveSpeed);
        ~Player();

        bool load(SDL_Surface *screenSurface);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;

        double getX();
        double getY();

    private:
        double moveSpeed, velocityX, velocityY, positionX, positionY;
    };
}
