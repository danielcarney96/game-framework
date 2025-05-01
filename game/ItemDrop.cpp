#include <iostream>
#include "ItemDrop.hpp"
#include "../engine/Texture.hpp"

namespace Game
{
    ItemDrop::ItemDrop(
        SDL_Rect texturePosition) : Engine::Entity(texturePosition)
    {
        positionX = static_cast<float>(texturePosition.x);
        positionY = static_cast<float>(texturePosition.y);
    }

    ItemDrop::~ItemDrop()
    {
        if (texture)
        {
            delete texture;
            texture = nullptr;
        }
    }

    bool ItemDrop::load(Engine::Renderer *renderer)
    {
        texture = new Engine::Texture("assets/Starfield3.png", renderer);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->getWidth();
        texturePosition.h = texture->getHeight();

        return true;
    }

    void ItemDrop::handleEvent(SDL_Event &e)
    {
    }

    void ItemDrop::update(float deltaTime)
    {
    }

    double ItemDrop::getX()
    {
        return positionX;
    }

    double ItemDrop::getY()
    {
        return positionY;
    }
}
