#pragma once

#include <SDL.h>
#include <SDL_ttf.h>
#include <iostream>

namespace Engine
{
    class Renderer
    {
    public:
        Renderer(SDL_Window *window, Uint32 flags);
        ~Renderer();

        SDL_Renderer *getRenderer();
        TTF_Font *getFont();

        void render(int x, int y, int w, int h, SDL_Texture *texture, double angle = 0.0);

    private:
        SDL_Renderer *renderer;
        TTF_Font *defaultFont;
    };
}
