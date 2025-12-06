#include "Game.hpp"
#include "Gameplay.hpp"
#include <SDL_image.h>
#include <random>

namespace Game
{
    Game::Game()
        : window(nullptr),
          renderer(nullptr),
          config(nullptr),
          isRunning(false)
    {
    }

    Game::~Game()
    {
        clean();
    }

    bool Game::init(const char *title)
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

        if (TTF_Init() < 0)
        {
            printf("Failed at TTF_Init: %s\n", TTF_GetError());
            return false;
        }

        config = new Engine::Config();
        if (config == NULL)
        {
            printf("Failed to setup config\n");
            return false;
        }

        window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            atoi(config->get("window_width")),
            atoi(config->get("window_height")),
            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

        if (window == NULL)
        {
            printf("Failed to setup window: %s\n", SDL_GetError());
            return false;
        }

        renderer = new Engine::Renderer(
            window,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (renderer == NULL)
        {
            printf("Failed to setup renderer\n");
            return false;
        }

        gameplay = std::make_unique<Gameplay>();
        if (!gameplay->init(renderer, config))
        {
            printf("Failed to init gameplay\n");
            return false;
        }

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

            if (event.type == SDL_KEYDOWN && event.key.repeat == 0 && event.key.keysym.sym == SDLK_f)
            {
                Uint32 flags = SDL_GetWindowFlags(window);
                if (flags & SDL_WINDOW_FULLSCREEN)
                {
                    SDL_SetWindowFullscreen(window, 0);
                }
                else
                {
                    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);

                    int w, h;
                    SDL_GetWindowSize(window, &w, &h);
                    config->set("window_width", std::to_string(w).c_str());
                    config->set("window_height", std::to_string(h).c_str());
                }
            }

            if (event.type == SDL_WINDOWEVENT)
            {
                handleWindowEvent(event);
            }

            gameplay->handleEvent(event);
        }
    }

    void Game::handleWindowEvent(SDL_Event &event)
    {
        if (event.window.event == SDL_WINDOWEVENT_RESIZED)
        {
            config->set("window_width", std::to_string(event.window.data1).c_str());
            config->set("window_height", std::to_string(event.window.data2).c_str());
        }

        if (event.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
        {
            SDL_ShowCursor(SDL_ENABLE);
        }
    }

    void Game::update(float deltaTime)
    {
        gameplay->update(deltaTime);
        if (gameplay->isGameOver())
        {
            isRunning = false;
        }
    }

    void Game::render()
    {
        gameplay->render();
    }

    bool Game::running() const
    {
        return isRunning;
    }

    void Game::clean()
    {
        gameplay.reset();

        if (window)
        {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        if (renderer)
        {
            delete renderer;
            renderer = nullptr;
        }

        if (config)
        {
            delete config;
            config = nullptr;
        }

        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
    }
}
