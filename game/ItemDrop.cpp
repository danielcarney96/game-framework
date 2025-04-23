#include <iostream>
#include "ItemDrop.hpp"
#include "../engine/TextureManager.hpp"

namespace Game
{
    ItemDrop::ItemDrop(
        SDL_Surface *texture,
        SDL_Rect texturePosition) : Engine::Entity(texture, texturePosition)
    {
        positionX = static_cast<float>(texturePosition.x);
        positionY = static_cast<float>(texturePosition.y);
    }

    ItemDrop::~ItemDrop()
    {
        if (texture)
        {
            SDL_FreeSurface(texture);
        }
    }

    bool ItemDrop::load(SDL_Surface *screenSurface)
    {
        texture = Engine::TextureManager::loadSurface("assets/Terran.png", screenSurface->format);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->w;
        texturePosition.h = texture->h;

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
