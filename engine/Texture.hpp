#pragma once

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <iostream>
#include "Renderer.hpp"

namespace Engine
{
    class Texture
    {
    public:
        Texture(std::string path, Renderer *renderer);
        Texture(std::string text, Renderer *renderer, SDL_Colour textColour);
        ~Texture();

        SDL_Texture *getTexture();

        int getWidth();
        int getHeight();

    private:
        SDL_Texture *texture;
        int width, height;
    };
}
