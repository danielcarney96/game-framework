#include <iostream>
#include <algorithm>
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
        if (velocityX == 0.0f && velocityY == 0.0f)
        {
            return;
        }

        positionX += velocityX * deltaTime;
        positionY += velocityY * deltaTime;

        // Simple friction to slow the fragments over time
        velocityX *= 0.90f;
        velocityY *= 0.90f;

        if (mapWidth > 0 && mapHeight > 0 && texture)
        {
            const int maxX = std::max(0, mapWidth - texture->getWidth());
            const int maxY = std::max(0, mapHeight - texture->getHeight());

            positionX = std::clamp(positionX, 0.0, static_cast<double>(maxX));
            positionY = std::clamp(positionY, 0.0, static_cast<double>(maxY));
        }

        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    void ItemDrop::setPosition(double x, double y)
    {
        positionX = x;
        positionY = y;
        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    void ItemDrop::setVelocity(double x, double y)
    {
        velocityX = x;
        velocityY = y;
    }

    void ItemDrop::setBounds(int width, int height)
    {
        mapWidth = width;
        mapHeight = height;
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
