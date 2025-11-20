#include "BreakableBody.hpp"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <random>
#include "../engine/Texture.hpp"

namespace Game
{
    BreakableBody::BreakableBody(SDL_Rect texturePosition) : Engine::Entity(texturePosition)
    {
        positionX = static_cast<float>(texturePosition.x);
        positionY = static_cast<float>(texturePosition.y);
    }

    BreakableBody::~BreakableBody()
    {
        if (texture)
        {
            delete texture;
            texture = nullptr;
        }
    }

    bool BreakableBody::load(Engine::Renderer *renderer, std::string path)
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

    void BreakableBody::setPosition(double x, double y)
    {
        positionX = x;
        positionY = y;
        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    void BreakableBody::setScale(double newScale)
    {
        scale = newScale;
    }

    int BreakableBody::getScaledWidth() const
    {
        return texture ? static_cast<int>(texture->getWidth() * scale) : 0;
    }

    int BreakableBody::getScaledHeight() const
    {
        return texture ? static_cast<int>(texture->getHeight() * scale) : 0;
    }

    SDL_Rect BreakableBody::getBounds() const
    {
        int width = getScaledWidth();
        int height = getScaledHeight();

        return SDL_Rect{
            static_cast<int>(positionX),
            static_cast<int>(positionY),
            width,
            height};
    }

    void BreakableBody::render(Engine::Renderer *renderer) const
    {
        if (!texture)
        {
            return;
        }

        renderer->render(
            texturePosition.x,
            texturePosition.y,
            getScaledWidth(),
            getScaledHeight(),
            texture->getTexture());
    }

    bool BreakableBody::isDestroyed() const
    {
        return texture == nullptr;
    }

    void BreakableBody::destroy(
        Engine::Renderer *renderer,
        int mapWidth,
        int mapHeight,
        std::vector<std::unique_ptr<ItemDrop>> &spawnedDrops) const
    {
        if (texture == nullptr)
        {
            return;
        }

        static const std::vector<std::string> fragmentAssetPool = {
            "assets/Comet.png",
            "assets/Comet2.png",
            "assets/Asteroid.png",
            "assets/Asteroid3.png",
            "assets/Asteroid4.png",
            "assets/Plasma.png",
            "assets/Plasma2.png"};

        std::mt19937 localRng(std::random_device{}());
        std::uniform_int_distribution<int> fragmentCountDist(5, 10);
        std::uniform_int_distribution<size_t> fragmentAssetDist(0, fragmentAssetPool.size() - 1);
        std::uniform_real_distribution<float> offsetDist(-static_cast<float>(getScaledWidth()) * 0.5f, static_cast<float>(getScaledWidth()) * 0.5f);
        std::uniform_real_distribution<float> angleDist(0.0f, static_cast<float>(std::numbers::pi_v<float> * 2.0f));
        std::uniform_real_distribution<float> speedDist(140.0f, 240.0f);

        const int fragmentCount = fragmentCountDist(localRng);
        const float centerX = static_cast<float>(positionX + getScaledWidth() * 0.5f);
        const float centerY = static_cast<float>(positionY + getScaledHeight() * 0.5f);

        for (int i = 0; i < fragmentCount; ++i)
        {
            auto drop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
            const std::string &assetPath = fragmentAssetPool[fragmentAssetDist(localRng)];

            if (!drop->load(renderer, assetPath))
            {
                continue;
            }

            float spawnX = centerX + offsetDist(localRng);
            float spawnY = centerY + offsetDist(localRng);

            spawnX = std::clamp(spawnX, 0.0f, static_cast<float>(std::max(0, mapWidth - drop->getTexture()->getWidth())));
            spawnY = std::clamp(spawnY, 0.0f, static_cast<float>(std::max(0, mapHeight - drop->getTexture()->getHeight())));

            drop->setPosition(spawnX, spawnY);
            drop->setBounds(mapWidth, mapHeight);

            const float angle = angleDist(localRng);
            const float speed = speedDist(localRng);
            drop->setVelocity(std::cos(angle) * speed, std::sin(angle) * speed);
            spawnedDrops.push_back(std::move(drop));
        }
    }
}
