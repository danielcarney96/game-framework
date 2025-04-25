#include "Renderer.hpp"

namespace Engine
{
    Renderer::Renderer(SDL_Window *window, Uint32 flags)
    {
        renderer = SDL_CreateRenderer(window, -1, flags);

        if (renderer == NULL)
        {
            return;
        }

        // Set a default font
        defaultFont = TTF_OpenFont("assets/SpaceNova.otf", 28);
        if (defaultFont == NULL)
        {
            SDL_DestroyRenderer(renderer);
            return;
        }

        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    }

    Renderer::~Renderer()
    {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;

        TTF_CloseFont(defaultFont);
        defaultFont = NULL;
    }

    SDL_Renderer *Renderer::getRenderer()
    {
        return renderer;
    }

    TTF_Font *Renderer::getFont()
    {
        return defaultFont;
    }

    void Renderer::render(int x, int y, int h, int w, SDL_Texture *texture)
    {
        SDL_Rect renderQuad = {x, y, w, h};

        // Render to screen
        SDL_RenderCopyEx(renderer, texture, {}, &renderQuad, 0.0, NULL, SDL_FLIP_NONE);
    }
}
