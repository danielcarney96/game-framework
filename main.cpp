#include <iostream>
#include <SDL_image.h>
#include "engine/Window.hpp"
#include "engine/Init.hpp"
#include "engine/Player.hpp"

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
    Engine::Player *player = new Engine::Player(0.0, 0.0);

    SDL_Surface *backgroundTile = loadSurface("assets/Background.png", screenSurface->format);
    if (backgroundTile == NULL)
    {
        printf("Failed to load background tile.\n");
        exit(3);
    }

    int tileW = backgroundTile->w;
    int tileH = backgroundTile->h;
    int screenW = screenSurface->w;
    int screenH = screenSurface->h;

    int lastTicks = SDL_GetTicks64();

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
            default:
                break;
            }

            player->handleEvent(event);
        }

        SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0, 0, 0));

        for (int y = 0; y < screenH; y += tileH)
        {
            for (int x = 0; x < screenW; x += tileW)
            {
                SDL_Rect destRect = {x, y, tileW, tileH};
                SDL_BlitSurface(backgroundTile, NULL, screenSurface, &destRect);
            }
        }

        int nowTicks = SDL_GetTicks64();
        float deltaTime = (nowTicks - lastTicks) * 0.001;
        lastTicks = nowTicks;

        player->update(deltaTime);

        SDL_Rect playerPos;
        playerPos.x = static_cast<int>(player->getX());
        playerPos.y = static_cast<int>(player->getY());
        SDL_BlitSurface(planetSurface, NULL, screenSurface, &playerPos);

        SDL_UpdateWindowSurface(window->getWindow());
    }

    delete window;
    window = NULL;
    SDL_Quit();

    return 0;
}
