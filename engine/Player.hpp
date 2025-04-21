#pragma once

#include <SDL.h>

namespace Engine
{
    class Player
    {
    public:
        Player(double x = 0, double y = 0);

        void handleEvent(SDL_Event &e)
        {
            if (e.type == SDL_KEYDOWN && e.key.repeat == 0)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_UP:
                    velocity_y = -velocity;
                    break;
                case SDLK_DOWN:
                    velocity_y = velocity;
                    break;
                case SDLK_LEFT:
                    velocity_x = -velocity;
                    break;
                case SDLK_RIGHT:
                    velocity_x = velocity;
                    break;
                }
            }
            else if (e.type == SDL_KEYUP && e.key.repeat == 0)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_UP:
                case SDLK_DOWN:
                    velocity_y = 0;
                    break;
                case SDLK_LEFT:
                case SDLK_RIGHT:
                    velocity_x = 0;
                    break;
                }
            }
        }

        void update(float deltaTime)
        {
            x += velocity_x * deltaTime;
            y += velocity_y * deltaTime;
        }

        void setVelocityX(double velocity)
        {
            velocity_x = velocity;
        }

        void setVelocityY(double velocity)
        {
            velocity_y = velocity;
        }

        double getX()
        {
            return x;
        }

        double getY()
        {
            return y;
        }

    private:
        double x, y, velocity = 0, velocity_x = 0, velocity_y = 0;
        SDL_Texture *texture;
    };
}
