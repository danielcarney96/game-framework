#include "Game.hpp"

namespace Game
{
    Game::Game() : isRunning(false)
    {
    }

    Game::~Game()
    {
        clean();
    }

    bool Game::init(const char *title, int width, int height)
    {
        if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
        {
            printf("Failed at SDL_INIT: %s\n", SDL_GetError());
            return false;
        }

        if (!IMG_Init(IMG_INIT_PNG))
        {
            printf("Failed at IMG_Init: %s\n", SDL_GetError());
            return false;
        }

        window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            width,
            height,
            SDL_WINDOW_SHOWN);
        if (window == NULL)
        {
            printf("Failed to setup window: %s\n", SDL_GetError());
            return false;
        }

        screenSurface = SDL_GetWindowSurface(window);
        if (screenSurface == NULL)
        {
            printf("Failed to get window surface: %s\n", SDL_GetError());
            return false;
        }

        player = new Player(nullptr, SDL_Rect{0, 0}, 100);
        player->load(screenSurface);

        background = new Background();
        background->load(screenSurface);

        isRunning = true;
        return true;
    }

    void Game::handleEvents()
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                isRunning = false;
                return;
            }

            player->handleEvent(event);
        }
    }

    void Game::update(float deltaTime)
    {
        player->update(deltaTime);
    }

    void Game::render()
    {
        SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0, 0, 0));

        background->render(screenSurface);
        player->render(screenSurface);

        SDL_UpdateWindowSurface(window);
    }

    bool Game::running() const
    {
        return isRunning;
    }

    void Game::clean()
    {
        if (screenSurface)
        {
            SDL_FreeSurface(screenSurface);
            screenSurface = nullptr;
        }

        if (window)
        {
            SDL_DestroyWindowSurface(window);
            window = nullptr;
        }

        IMG_Quit();
        SDL_Quit();
    }
}
