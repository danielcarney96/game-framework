#pragma once

#include "SDL.h"

namespace Game
{
    class Background
    {
    public:
        bool load(SDL_Surface *screenSurface);
        void render(SDL_Surface *screenSurface);

    private:
        SDL_Surface *texture;
    };
}
