#include "Game.hpp"
#include <SDL_image.h>

namespace Game
{
    Game::Game() : isRunning(false)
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

        renderer = new Engine::Renderer(window, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (renderer == NULL)
        {
            printf("Failed to setup renderer\n");
            return false;
        }

        player = new Player(SDL_Rect{0, 0}, 200);
        if (!player->load(renderer))
        {
            printf("Failed to load player texture\n");
            return false;
        }

        background = new Background();
        if (!background->load(renderer))
        {
            printf("Failed to load background texture\n");
            return false;
        }

        itemDrop = new ItemDrop({50, 50});
        if (!itemDrop->load(renderer, "assets/Starfield3.png"))
        {
            printf("Failed to load item drop texture\n");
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

            if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    config->set("window_width", std::to_string(event.window.data1).c_str());
                    config->set("window_height", std::to_string(event.window.data2).c_str());
                }
            }

            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_f)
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
            }

            player->handleEvent(event);
        }
    }

    void Game::update(float deltaTime)
    {
        player->update(deltaTime);

        if (itemDrop == nullptr)
        {
            return;
        }

        if (player->getX() < itemDrop->getX() + itemDrop->getTexture()->getWidth() &&
            player->getX() + player->getTexture()->getWidth() > itemDrop->getX() &&
            player->getY() < itemDrop->getY() + itemDrop->getTexture()->getHeight() &&
            player->getY() + player->getTexture()->getHeight() > itemDrop->getY())
        {
            player->addScore(1);
            delete itemDrop;
            itemDrop = nullptr;
        }
    }

    void Game::render()
    {
        SDL_SetRenderDrawColor(renderer->getRenderer(), 0xFF, 0xFF, 0xFF, 0xFF);
        SDL_RenderClear(renderer->getRenderer());

        background->render(
            renderer,
            atoi(config->get("window_width")),
            atoi(config->get("window_height")));

        if (itemDrop != nullptr)
        {
            renderer->render(
                itemDrop->getX(),
                itemDrop->getY(),
                itemDrop->getTexture()->getWidth(),
                itemDrop->getTexture()->getHeight(),
                itemDrop->getTexture()->getTexture());
        }

        renderer->render(
            player->getX(),
            player->getY(),
            player->getTexture()->getWidth(),
            player->getTexture()->getHeight(),
            player->getTexture()->getTexture());

        Engine::Texture *scoreTexture = new Engine::Texture(
            std::to_string(player->getScore()),
            renderer,
            {255, 255, 255, 255});

        renderer->render(
            atoi(config->get("window_width")) - scoreTexture->getWidth() - 10,
            10,
            scoreTexture->getWidth(),
            scoreTexture->getHeight(),
            scoreTexture->getTexture());

        SDL_RenderPresent(renderer->getRenderer());
    }

    bool Game::running() const
    {
        return isRunning;
    }

    void Game::clean()
    {
        if (window)
        {
            SDL_DestroyWindowSurface(window);
            window = nullptr;
        }

        if (renderer)
        {
            delete renderer;
            renderer = nullptr;
        }

        IMG_Quit();
        SDL_Quit();
    }
}
