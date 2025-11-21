#include "MapGenerator.hpp"
#include <algorithm>

namespace Game
{
    MapGenerator::MapGenerator() : rng(std::random_device{}())
    {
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
        int mapHeight,
        int wave)
    {
        MapGenerationResult result;

        if (renderer == nullptr || mapWidth <= 0 || mapHeight <= 0)
        {
            return result;
        }

        std::uniform_int_distribution<int> breakableCountDist(
            2 + wave / 3,
            3 + wave / 2);
        std::uniform_int_distribution<size_t> breakableIndexDist(0, breakableAssetPool.size() - 1);
        std::uniform_real_distribution<double> breakableScaleDist(1.6, 2.4);
        std::uniform_int_distribution<int> enemyCountDist(
            3 + wave,
            4 + wave + wave / 2);
        std::uniform_real_distribution<double> enemySpeedDist(
            55.0 + wave * 4.0,
            85.0 + wave * 5.5);

        const int breakableTarget = std::max(1, breakableCountDist(rng));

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

        const int enemyTarget = std::max(1, enemyCountDist(rng));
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

    std::vector<std::unique_ptr<Enemy>> MapGenerator::generateEnemiesOnly(
        Engine::Renderer *renderer,
        int mapWidth,
        int mapHeight,
        int wave)
    {
        std::vector<std::unique_ptr<Enemy>> enemies;
        if (!renderer || mapWidth <= 0 || mapHeight <= 0)
        {
            return enemies;
        }

        std::uniform_int_distribution<int> enemyCountDist(
            3 + wave,
            4 + wave + wave / 2);
        std::uniform_real_distribution<double> enemySpeedDist(
            55.0 + wave * 4.0,
            85.0 + wave * 5.5);
        std::uniform_int_distribution<size_t> enemyIndexDist(0, enemyAssetPool.size() - 1);
        std::uniform_int_distribution<int> sideDist(0, 3);

        const int enemyTarget = std::max(1, enemyCountDist(rng));
        for (int i = 0; i < enemyTarget; ++i)
        {
            auto enemy = std::make_unique<Enemy>(SDL_Rect{0, 0, 0, 0}, enemySpeedDist(rng));
            const std::string &enemyAsset = enemyAssetPool[enemyIndexDist(rng)];

            if (!enemy->load(renderer, enemyAsset))
            {
                continue;
            }

            int spawnSide = sideDist(rng);
            int x = 0;
            int y = 0;

            switch (spawnSide)
            {
            case 0: // left
                x = -enemy->getBounds().w;
                y = rng() % mapHeight;
                break;
            case 1: // right
                x = mapWidth;
                y = rng() % mapHeight;
                break;
            case 2: // top
                x = rng() % mapWidth;
                y = -enemy->getBounds().h;
                break;
            case 3: // bottom
            default:
                x = rng() % mapWidth;
                y = mapHeight;
                break;
            }

            enemy->setPosition(x, y);
            enemies.push_back(std::move(enemy));
        }

        return enemies;
    }
}
