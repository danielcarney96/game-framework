#pragma once

#include <SDL.h>

namespace Engine
{
    class Player
    {
    public:
        Player(double x = 0, double y = 0);

        void handleEvent(SDL_Event &e);
        void update(float deltaTime);
        void render(SDL_Renderer *renderer);

        double getX() const;
        double getY() const;

        void setVelocityX(double velocity);
        void setVelocityY(double velocity);

    private:
        double x, y;
        double velocity_x, velocity_y;
        double velocity;
        SDL_Texture *texture;
    };
}
