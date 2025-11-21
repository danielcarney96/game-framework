#pragma once

#include <SDL.h>
#include <memory>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"
#include "Player.hpp"

namespace Game
{
    class Moon : public Engine::Entity
    {
    public:
        Moon(SDL_Rect texturePosition, float radius, float angularSpeed);
        ~Moon();

        bool load(Engine::Renderer *renderer, std::string path);
        void update(float deltaTime, Player *player);
        SDL_Rect getBounds() const;

    private:
        float radius;
        float angle;
        float angularSpeed;
    };
}
