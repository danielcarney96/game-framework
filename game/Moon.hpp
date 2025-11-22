#pragma once

#include <SDL.h>
#include <memory>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"
#include "Player.hpp"
#include "Upgrade.hpp"

namespace Game
{
    class Moon : public Engine::Entity, public UpgradeEffect
    {
    public:
        Moon(SDL_Rect texturePosition, float radius, float angularSpeed);
        ~Moon();

        bool load(Engine::Renderer *renderer, std::string path);
        void update(float deltaTime, Player *player);
        SDL_Rect getBounds() const;
        UpgradeType getType() const override { return UpgradeType::Moon; }
        std::string getName() const override { return "Moon"; }
        void setOrbitPhase(float angle);
        void setRadius(float r);

    private:
        float radius;
        float angle;
        float baseAngle = 0.0f;
        float angularSpeed;
    };
}
