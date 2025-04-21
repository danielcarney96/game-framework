#pragma once

#include <SDL.h>
#include <SDL_image.h>
#include "string"

namespace Engine
{
    class TextureManager
    {
    public:
        static SDL_Surface *loadSurface(const std::string &path, SDL_PixelFormat *format);
    };
}
