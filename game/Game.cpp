#include "Game.hpp"
#include <SDL_image.h>

namespace Game
{
    Game::Game()
        : window(nullptr),
          renderer(nullptr),
          config(nullptr),
          player(nullptr),
          background(nullptr),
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

        mapGenerator = std::make_unique<MapGenerator>();
        MapGenerationResult generation = mapGenerator->generate(
            renderer,
            atoi(config->get("window_width")),
            atoi(config->get("window_height")));
        itemDrops = std::move(generation.itemDrops);
        breakableBodies = std::move(generation.breakableBodies);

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

        const int mapWidth = atoi(config->get("window_width"));
        const int mapHeight = atoi(config->get("window_height"));

        player->wrapPosition(mapWidth, mapHeight);

        for (auto &drop : itemDrops)
        {
            drop->update(deltaTime);
        }

        if (mapGenerator && itemDrops.empty() && breakableBodies.empty())
        {
            MapGenerationResult generation = mapGenerator->generate(
                renderer,
                mapWidth,
                mapHeight);
            itemDrops = std::move(generation.itemDrops);
            breakableBodies = std::move(generation.breakableBodies);
        }

        SDL_Rect playerBounds = {
            static_cast<int>(player->getX()),
            static_cast<int>(player->getY()),
            player->getTexture()->getWidth(),
            player->getTexture()->getHeight()};

        for (auto it = breakableBodies.begin(); it != breakableBodies.end();)
        {
            SDL_Rect bodyBounds = (*it)->getBounds();

            if (SDL_HasIntersection(&playerBounds, &bodyBounds))
            {
                std::vector<std::unique_ptr<ItemDrop>> fragments;
                (*it)->destroy(renderer, mapWidth, mapHeight, fragments);
                itemDrops.insert(itemDrops.end(),
                                 std::make_move_iterator(fragments.begin()),
                                 std::make_move_iterator(fragments.end()));

                it = breakableBodies.erase(it);
            }
            else
            {
                ++it;
            }
        }

        for (auto it = itemDrops.begin(); it != itemDrops.end();)
        {
            SDL_Rect dropBounds = (*it)->getBounds();

            if (SDL_HasIntersection(&playerBounds, &dropBounds))
            {
                player->addScore(1);
                it = itemDrops.erase(it);
            }
            else
            {
                ++it;
            }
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

        for (const auto &body : breakableBodies)
        {
            body->render(renderer);
        }

        for (const auto &drop : itemDrops)
        {
            renderer->render(
                drop->getX(),
                drop->getY(),
                drop->getTexture()->getWidth(),
                drop->getTexture()->getHeight(),
                drop->getTexture()->getTexture());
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

        delete scoreTexture;
        scoreTexture = nullptr;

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
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        itemDrops.clear();
        breakableBodies.clear();

        if (player)
        {
            delete player;
            player = nullptr;
        }

        if (background)
        {
            delete background;
            background = nullptr;
        }

        mapGenerator.reset();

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
