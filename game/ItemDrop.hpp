#pragma once

#include <SDL.h>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    class ItemDrop : public Engine::Entity
    {
    public:
        ItemDrop(SDL_Rect texturePosition);
        ~ItemDrop();

        bool load(Engine::Renderer *renderer);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;

        double getX();
        double getY();

    private:
        double positionX, positionY;
    };
}
