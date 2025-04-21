#include "Entity.hpp"

namespace Engine
{
    Entity::Entity(SDL_Surface *texture, SDL_Rect texturePosition)
        : texture(texture), texturePosition(texturePosition)
    {
    }

    Entity::~Entity()
    {
        if (texture)
        {
            SDL_FreeSurface(texture);
        }
    }

    void Entity::update(float deltaTime)
    {
    }

    void Entity::render(SDL_Surface *screenSurface)
    {
        if (texture)
        {
            SDL_BlitSurface(texture, nullptr, screenSurface, &texturePosition);
        }
    }
}
