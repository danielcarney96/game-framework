#include "TextureManager.hpp"

namespace Engine
{
    SDL_Surface *TextureManager::loadSurface(const std::string &path, SDL_PixelFormat *format)
    {
        SDL_Surface *optimizedSurface = NULL;

        SDL_Surface *loadedSurface = IMG_Load(path.c_str());
        if (loadedSurface == NULL)
        {
            printf("Unable to load image %s! SDL_image Error: %s\n", path.c_str(), IMG_GetError());
        }
        else
        {
            optimizedSurface = SDL_ConvertSurface(loadedSurface, format, 0);
            if (optimizedSurface == NULL)
            {
                printf("Unable to optimize image %s! SDL Error: %s\n", path.c_str(), SDL_GetError());
            }

            SDL_FreeSurface(loadedSurface);
        }

        return optimizedSurface;
    }
}
