#pragma once

#include <SDL.h>
#include "../engine/Entity.hpp"

namespace Game
{
    class Player : public Engine::Entity
    {
    public:
        Player(SDL_Rect texturePosition, double moveSpeed);
        ~Player();

        bool load(Engine::Renderer *renderer);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;
        void wrapPosition(int mapWidth, int mapHeight);

        Uint64 getScore() const;
        void addScore(Uint64 score);
        void removeScore(Uint64 score);

        double getX();
        double getY();

    private:
        double moveSpeed, velocityX, velocityY, positionX, positionY;

        Uint64 score = 0;

        bool keyUp = false;
        bool keyDown = false;
        bool keyLeft = false;
        bool keyRight = false;
    };
}
