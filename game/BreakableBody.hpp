#pragma once

#include <string>
#include <vector>
#include <SDL.h>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"
#include "ItemDrop.hpp"

namespace Game
{
    class BreakableBody : public Engine::Entity
    {
    public:
        BreakableBody(SDL_Rect texturePosition);
        ~BreakableBody();

        bool load(Engine::Renderer *renderer, std::string path);
        void setPosition(double x, double y);
        void setScale(double newScale);
        int getScaledWidth() const;
        int getScaledHeight() const;
        SDL_Rect getBounds() const;
        void render(Engine::Renderer *renderer) const;

        bool isDestroyed() const;
        void destroy(
            Engine::Renderer *renderer,
            int mapWidth,
            int mapHeight,
            std::vector<std::unique_ptr<ItemDrop>> &spawnedDrops) const;

    private:
        double positionX, positionY;
        double scale = 1.0;
    };
}
