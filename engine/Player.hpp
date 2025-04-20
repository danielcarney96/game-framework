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
            if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_UP:
                    y -= velocity_y;
                    break;
                case SDLK_DOWN:
                    y += velocity_y;
                    break;
                case SDLK_LEFT:
                    x -= velocity_x;
                    break;
                case SDLK_RIGHT:
                    x += velocity_x;
                    break;
                }
            }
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
        double x, y, velocity_x = 0, velocity_y = 0;
        SDL_Texture *texture;
    };
}
