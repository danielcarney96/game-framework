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
        type = Type::Resource;
        healAmount = 0;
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
        positionX += velocityX * deltaTime;
        positionY += velocityY * deltaTime;
        ageSeconds += static_cast<float>(deltaTime);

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

        if (spawning && spawnDuration > 0.0f)
        {
            spawnTimer += static_cast<float>(deltaTime);
            float t = std::min(spawnTimer / spawnDuration, 1.0f);
            scale = spawnStartScale + (1.0f - spawnStartScale) * t;
            if (t >= 1.0f)
            {
                spawning = false;
                scale = 1.0f;
            }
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

    void ItemDrop::setPickupDelay(float seconds)
    {
        pickupDelay = seconds;
        ageSeconds = 0.0f;
    }

    float ItemDrop::getAlpha() const
    {
        return alpha;
    }

    float ItemDrop::getScale() const
    {
        return scale;
    }

    void ItemDrop::triggerSpawnPop(float durationSeconds, float startScale)
    {
        spawnDuration = durationSeconds;
        spawnStartScale = startScale;
        spawnTimer = 0.0f;
        spawning = durationSeconds > 0.0f && startScale > 1.0f;
        scale = spawning ? startScale : 1.0f;
    }

    void ItemDrop::setType(Type type, int healAmount)
    {
        this->type = type;
        this->healAmount = healAmount;
    }

    ItemDrop::Type ItemDrop::getType() const
    {
        return type;
    }

    int ItemDrop::getHealAmount() const
    {
        return healAmount;
    }

    bool ItemDrop::canBePicked() const
    {
        return ageSeconds >= pickupDelay;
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
