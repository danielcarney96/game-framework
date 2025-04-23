#pragma once

#include <SDL.h>
#include "../engine/Entity.hpp"

namespace Game
{
    class ItemDrop : public Engine::Entity
    {
    public:
        ItemDrop(SDL_Surface *texture, SDL_Rect texturePosition);
        ~ItemDrop();

        bool load(SDL_Surface *screenSurface);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;

        double getX();
        double getY();

    private:
        double positionX, positionY;
    };
}
