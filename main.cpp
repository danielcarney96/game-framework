#include <iostream>
#include "engine/Window.hpp"
#include "engine/Init.hpp"
#include <SDL_image.h>

bool init()
{
    if (Engine::init(SDL_INIT_VIDEO) < 0)
    {
        return false;
    }

    if (!IMG_Init(IMG_INIT_PNG))
    {
        return false;
    }

    return true;
}

SDL_Surface *loadSurface(std::string path, SDL_PixelFormat *format)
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

int main(int argc, char *args[])
{
    if (!init())
    {
        printf("Failed to init engine: %s\n", SDL_GetError());
        exit(1);
    }

    Engine::Window *window = new Engine::Window("Hello");
    if (window == NULL)
    {
        printf("Failed to setup window: %s\n", SDL_GetError());
        exit(2);
    }

    SDL_Surface *screenSurface = NULL;
    SDL_Surface *planetSurface = NULL;

    screenSurface = SDL_GetWindowSurface(window->getWindow());
    planetSurface = loadSurface("assets/Baren.png", screenSurface->format);

    bool quit = false;

    SDL_Rect planet_pos;
    double planet_x = 0.0;
    double planet_y = 0.0;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    planet_y -= 10;
                    break;
                case SDLK_DOWN:
                    planet_y += 10;
                    break;
                case SDLK_LEFT:
                    planet_x -= 10;
                    break;
                case SDLK_RIGHT:
                    planet_x += 10;
                    break;
                default:
                    break;
                }
                break;
            default:
                break;
            }
        }

        planet_pos.x = planet_x;
        planet_pos.y = planet_y;

        SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0, 0, 0));
        SDL_BlitSurface(planetSurface, NULL, screenSurface, &planet_pos);

        SDL_UpdateWindowSurface(window->getWindow());
    }

    delete window;
    window = NULL;
    SDL_Quit();

    return 0;
}
