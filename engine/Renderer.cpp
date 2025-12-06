#include "Renderer.hpp"
#include "Assets.hpp"

namespace Engine
{
    Renderer::Renderer(SDL_Window *window, Uint32 flags)
    {
        renderer = SDL_CreateRenderer(window, -1, flags);
        if (renderer == NULL)
        {
            printf("Failed creating renderer: %s\n", SDL_GetError());
            return;
        }

        Assets::init();

        // Set a default font
        defaultFont = TTF_OpenFont(Assets::resolve("assets/SpaceNova.otf").c_str(), 28);
        if (defaultFont == NULL)
        {
            SDL_DestroyRenderer(renderer);
            printf("Failed loading default font: %s\n", TTF_GetError());
            return;
        }

        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    }

    Renderer::~Renderer()
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;

        TTF_CloseFont(defaultFont);
        defaultFont = nullptr;
    }

    SDL_Renderer *Renderer::getRenderer()
    {
        return renderer;
    }

    TTF_Font *Renderer::getFont()
    {
        return defaultFont;
    }

    void Renderer::render(int x, int y, int w, int h, SDL_Texture *texture, double angle)
    {
        SDL_Rect renderQuad = {x, y, w, h};

        // Render to screen
        SDL_RenderCopyEx(renderer, texture, NULL, &renderQuad, angle, NULL, SDL_FLIP_NONE);
    }
}
