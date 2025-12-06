#include "Texture.hpp"
#include "Assets.hpp"

namespace Engine
{
    Texture::Texture(std::string path, Renderer *renderer)
    {
        SDL_Surface *loadedSurface = IMG_Load(Assets::resolve(path).c_str());
        if (loadedSurface == NULL)
        {
            return;
        }

        SDL_SetColorKey(loadedSurface, SDL_TRUE, SDL_MapRGB(loadedSurface->format, 0, 0xFF, 0xFF));

        texture = SDL_CreateTextureFromSurface(renderer->getRenderer(), loadedSurface);
        if (texture == NULL)
        {
            SDL_FreeSurface(loadedSurface);
            return;
        }

        width = loadedSurface->w;
        height = loadedSurface->h;

        SDL_FreeSurface(loadedSurface);
    }

    Texture::Texture(std::string text, Renderer *renderer, SDL_Colour textColour)
    {
        SDL_Surface *textSurface = TTF_RenderText_Solid(renderer->getFont(), text.c_str(), textColour);
        if (textSurface == NULL)
        {
            return;
        }

        texture = SDL_CreateTextureFromSurface(renderer->getRenderer(), textSurface);

        width = textSurface->w;
        height = textSurface->h;

        SDL_FreeSurface(textSurface);
    }

    SDL_Texture *Texture::getTexture()
    {
        return texture;
    }

    int Texture::getWidth()
    {
        return width;
    }

    int Texture::getHeight()
    {
        return height;
    }

    Texture::~Texture()
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}
