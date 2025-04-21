#pragma once

#include <SDL.h>

namespace Engine
{
    class Entity
    {
    public:
        Entity(SDL_Surface *texture, SDL_Rect texturePosition);
        ~Entity();
        virtual void update(float deltaTime);
        virtual void render(SDL_Surface *screenSurface);

    protected:
        SDL_Surface *texture;
        SDL_Rect texturePosition;
    };
}
