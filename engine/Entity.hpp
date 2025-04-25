#pragma once

#include <SDL.h>
#include "Texture.hpp"

namespace Engine
{
    class Entity
    {
    public:
        Entity(SDL_Rect texturePosition);
        ~Entity();
        virtual void update(float deltaTime);
        virtual Texture *getTexture();

    protected:
        SDL_Rect texturePosition;
        Texture *texture;
    };
}
