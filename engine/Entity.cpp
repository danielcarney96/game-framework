#include "Entity.hpp"

namespace Engine
{
    Entity::Entity(SDL_Rect texturePosition)
        : texturePosition(texturePosition)
    {
    }

    Entity::~Entity()
    {
    }

    void Entity::update(float deltaTime)
    {
    }

    Texture *Entity::getTexture()
    {
        return texture;
    }
}
