#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>
#include <SDL.h>
#include "ItemDrop.hpp"
#include "BreakableBody.hpp"
#include "Enemy.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    struct MapGenerationResult
    {
        std::vector<std::unique_ptr<ItemDrop>> itemDrops;
        std::vector<std::unique_ptr<BreakableBody>> breakableBodies;
        std::vector<std::unique_ptr<Enemy>> enemies;
    };

    class MapGenerator
    {
    public:
        MapGenerator();

        MapGenerationResult generate(
            Engine::Renderer *renderer,
            int mapWidth,
            int mapHeight,
            int wave);

        std::vector<std::unique_ptr<Enemy>> generateEnemiesOnly(
            Engine::Renderer *renderer,
            int mapWidth,
            int mapHeight,
            int wave);

    private:
        std::mt19937 rng;
        std::vector<std::string> breakableAssetPool;
        std::vector<std::string> enemyAssetPool;

        bool overlapsExisting(
            const SDL_Rect &candidate,
            const std::vector<std::unique_ptr<ItemDrop>> &existing,
            const std::vector<std::unique_ptr<BreakableBody>> &breakables,
            const std::vector<std::unique_ptr<Enemy>> &enemies) const;
    };
}
