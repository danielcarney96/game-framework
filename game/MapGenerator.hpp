#pragma once

#include <memory>
#include <random>
#include <string>
#include <vector>
#include <SDL.h>
#include "ItemDrop.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    class MapGenerator
    {
    public:
        MapGenerator();

        std::vector<std::unique_ptr<ItemDrop>> generate(
            Engine::Renderer *renderer,
            int mapWidth,
            int mapHeight);

    private:
        std::mt19937 rng;
        std::vector<std::string> assetPool;

        bool overlapsExisting(
            const SDL_Rect &candidate,
            const std::vector<std::unique_ptr<ItemDrop>> &existing) const;
    };
}
