#include "MapGenerator.hpp"
#include <algorithm>

namespace Game
{
    MapGenerator::MapGenerator() : rng(std::random_device{}())
    {
        assetPool = {
            "assets/Comet.png",
            "assets/Comet2.png",
            "assets/Asteroid.png",
            "assets/Asteroid2.png",
            "assets/Asteroid3.png",
            "assets/Asteroid4.png",
            "assets/Plasma.png",
            "assets/Plasma2.png"};
    }

    bool MapGenerator::overlapsExisting(
        const SDL_Rect &candidate,
        const std::vector<std::unique_ptr<ItemDrop>> &existing) const
    {
        for (const auto &drop : existing)
        {
            SDL_Rect other = drop->getBounds();
            if (SDL_HasIntersection(&candidate, &other))
            {
                return true;
            }
        }

        return false;
    }

    std::vector<std::unique_ptr<ItemDrop>> MapGenerator::generate(
        Engine::Renderer *renderer,
        int mapWidth,
        int mapHeight)
    {
        std::vector<std::unique_ptr<ItemDrop>> drops;

        if (renderer == nullptr || mapWidth <= 0 || mapHeight <= 0 || assetPool.empty())
        {
            return drops;
        }

        std::uniform_int_distribution<int> countDist(8, 14);
        std::uniform_int_distribution<size_t> textureIndexDist(0, assetPool.size() - 1);

        const int targetCount = countDist(rng);

        for (int i = 0; i < targetCount; ++i)
        {
            auto drop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
            const std::string &assetPath = assetPool[textureIndexDist(rng)];

            if (!drop->load(renderer, assetPath))
            {
                continue;
            }

            const int maxX = std::max(0, mapWidth - drop->getTexture()->getWidth());
            const int maxY = std::max(0, mapHeight - drop->getTexture()->getHeight());

            std::uniform_int_distribution<int> xDist(0, maxX);
            std::uniform_int_distribution<int> yDist(0, maxY);

            SDL_Rect candidate = {0, 0, drop->getTexture()->getWidth(), drop->getTexture()->getHeight()};
            bool placed = false;

            for (int attempt = 0; attempt < 25; ++attempt)
            {
                candidate.x = xDist(rng);
                candidate.y = yDist(rng);

                if (!overlapsExisting(candidate, drops))
                {
                    placed = true;
                    break;
                }
            }

            if (!placed)
            {
                candidate.x = xDist(rng);
                candidate.y = yDist(rng);
            }

            drop->setPosition(candidate.x, candidate.y);
            drops.push_back(std::move(drop));
        }

        return drops;
    }
}
