#pragma once

#include <SDL.h>
#include <memory>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    class Enemy : public Engine::Entity
    {
    public:
        Enemy(SDL_Rect texturePosition, double speed);
        ~Enemy();

        bool load(Engine::Renderer *renderer, std::string path);

        void updateTowardsPlayer(float deltaTime, double targetX, double targetY);
        void setPosition(double x, double y);
        SDL_Rect getBounds() const;
        double getX() const;
        double getY() const;

    private:
        double positionX, positionY;
        double speed;
    };
}
