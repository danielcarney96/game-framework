#include "MapGenerator.hpp"
#include <algorithm>

namespace Game
{
    MapGenerator::MapGenerator() : rng(std::random_device{}())
    {
        itemAssetPool = {
            "assets/Comet.png",
            "assets/Comet2.png",
            "assets/Asteroid.png",
            "assets/Asteroid2.png",
            "assets/Asteroid3.png",
            "assets/Asteroid4.png",
            "assets/Plasma.png",
            "assets/Plasma2.png"};

        breakableAssetPool = {
            "assets/GasGiant.png",
            "assets/GasGiant2.png",
            "assets/GasGiant3.png",
            "assets/GasGiant4.png",
            "assets/BlackHole.png",
            "assets/BlackHole2.png",
            "assets/BlackHole3t.png",
            "assets/BlackHole4.png"};

        enemyAssetPool = {
            "assets/Tech.png",
            "assets/Tech2.png",
            "assets/Ring10.png",
            "assets/Ring11.png"};
    }

    bool MapGenerator::overlapsExisting(
        const SDL_Rect &candidate,
        const std::vector<std::unique_ptr<ItemDrop>> &existing,
        const std::vector<std::unique_ptr<BreakableBody>> &breakables,
        const std::vector<std::unique_ptr<Enemy>> &enemies) const
    {
        for (const auto &drop : existing)
        {
            SDL_Rect other = drop->getBounds();
            if (SDL_HasIntersection(&candidate, &other))
            {
                return true;
            }
        }

        for (const auto &body : breakables)
        {
            SDL_Rect other = body->getBounds();
            if (SDL_HasIntersection(&candidate, &other))
            {
                return true;
            }
        }

        for (const auto &enemy : enemies)
        {
            SDL_Rect other = enemy->getBounds();
            if (SDL_HasIntersection(&candidate, &other))
            {
                return true;
            }
        }

        return false;
    }

    MapGenerationResult MapGenerator::generate(
        Engine::Renderer *renderer,
        int mapWidth,
        int mapHeight)
    {
        MapGenerationResult result;

        if (renderer == nullptr || mapWidth <= 0 || mapHeight <= 0 || itemAssetPool.empty())
        {
            return result;
        }

        std::uniform_int_distribution<int> countDist(8, 14);
        std::uniform_int_distribution<size_t> textureIndexDist(0, itemAssetPool.size() - 1);

        const int targetCount = countDist(rng);

        std::uniform_int_distribution<int> breakableCountDist(2, 3);
        std::uniform_int_distribution<size_t> breakableIndexDist(0, breakableAssetPool.size() - 1);
        std::uniform_real_distribution<double> breakableScaleDist(1.6, 2.4);
        std::uniform_int_distribution<int> enemyCountDist(3, 5);
        std::uniform_real_distribution<double> enemySpeedDist(55.0, 85.0);

        const int breakableTarget = breakableCountDist(rng);

        for (int i = 0; i < breakableTarget; ++i)
        {
            auto body = std::make_unique<BreakableBody>(SDL_Rect{0, 0, 0, 0});
            const std::string &bodyAsset = breakableAssetPool[breakableIndexDist(rng)];

            if (!body->load(renderer, bodyAsset))
            {
                continue;
            }

            body->setScale(breakableScaleDist(rng));

            const int maxX = std::max(0, mapWidth - body->getScaledWidth());
            const int maxY = std::max(0, mapHeight - body->getScaledHeight());
            std::uniform_int_distribution<int> xDist(0, maxX);
            std::uniform_int_distribution<int> yDist(0, maxY);
            SDL_Rect candidate = {0, 0, body->getScaledWidth(), body->getScaledHeight()};
            bool placed = false;

            for (int attempt = 0; attempt < 25; ++attempt)
            {
                candidate.x = xDist(rng);
                candidate.y = yDist(rng);

                if (!overlapsExisting(candidate, result.itemDrops, result.breakableBodies, result.enemies))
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

            body->setPosition(candidate.x, candidate.y);
            result.breakableBodies.push_back(std::move(body));
        }

        for (int i = 0; i < targetCount; ++i)
        {
            auto drop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
            const std::string &assetPath = itemAssetPool[textureIndexDist(rng)];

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

                if (!overlapsExisting(candidate, result.itemDrops, result.breakableBodies, result.enemies))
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
            drop->setBounds(mapWidth, mapHeight);
            result.itemDrops.push_back(std::move(drop));
        }

        const int enemyTarget = enemyCountDist(rng);
        std::uniform_int_distribution<size_t> enemyIndexDist(0, enemyAssetPool.size() - 1);
        for (int i = 0; i < enemyTarget; ++i)
        {
            auto enemy = std::make_unique<Enemy>(SDL_Rect{0, 0, 0, 0}, enemySpeedDist(rng));
            const std::string &enemyAsset = enemyAssetPool[enemyIndexDist(rng)];

            if (!enemy->load(renderer, enemyAsset))
            {
                continue;
            }

            const int maxX = std::max(0, mapWidth - enemy->getBounds().w);
            const int maxY = std::max(0, mapHeight - enemy->getBounds().h);
            std::uniform_int_distribution<int> xDist(0, maxX);
            std::uniform_int_distribution<int> yDist(0, maxY);

            SDL_Rect candidate = {0, 0, enemy->getBounds().w, enemy->getBounds().h};
            bool placed = false;

            for (int attempt = 0; attempt < 25; ++attempt)
            {
                candidate.x = xDist(rng);
                candidate.y = yDist(rng);

                if (!overlapsExisting(candidate, result.itemDrops, result.breakableBodies, result.enemies))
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

            enemy->setPosition(candidate.x, candidate.y);
            result.enemies.push_back(std::move(enemy));
        }

        return result;
    }
}
