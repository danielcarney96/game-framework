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

    bool ItemDrop::load(Engine::Renderer *renderer, std::string path)
    {
        texture = new Engine::Texture(path, renderer);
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

    void ItemDrop::setPosition(double x, double y)
    {
        positionX = x;
        positionY = y;
        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    SDL_Rect ItemDrop::getBounds() const
    {
        int width = texture ? texture->getWidth() : 0;
        int height = texture ? texture->getHeight() : 0;

        return SDL_Rect{
            static_cast<int>(positionX),
            static_cast<int>(positionY),
            width,
            height};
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
