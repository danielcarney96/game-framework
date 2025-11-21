#include "Game.hpp"
#include <SDL_image.h>
#include <random>
#include <algorithm>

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

        renderer = new Engine::Renderer(
            window,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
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
        startWave(currentWave);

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

            if (upgradePending)
            {
                handleUpgradeInput(event);
            }
            else
            {
                player->handleEvent(event);
            }
        }
    }

    void Game::update(float deltaTime)
    {
        if (upgradePending)
        {
            player->clearMovementInput();
        }

        player->update(deltaTime);

        const int mapWidth = atoi(config->get("window_width"));
        const int mapHeight = atoi(config->get("window_height"));

        player->wrapPosition(mapWidth, mapHeight);

        for (auto &drop : itemDrops)
        {
            drop->update(deltaTime);
        }

        if (upgradePending)
        {
            return;
        }

        if (mapGenerator && enemies.empty())
        {
            if (currentWave < maxWave)
            {
                ++currentWave;
            }
            startWave(currentWave);
        }

        SDL_Rect playerBounds = {
            static_cast<int>(player->getX()),
            static_cast<int>(player->getY()),
            player->getTexture()->getWidth(),
            player->getTexture()->getHeight()};

        for (auto &enemy : enemies)
        {
            enemy->updateTowardsPlayer(deltaTime, player->getX(), player->getY());
        }

        for (auto &moon : moons)
        {
            moon->update(deltaTime, player);
        }

        for (auto moonIt = moons.begin(); moonIt != moons.end(); ++moonIt)
        {
            SDL_Rect moonBounds = (*moonIt)->getBounds();
            for (auto enemyIt = enemies.begin(); enemyIt != enemies.end();)
            {
                SDL_Rect enemyBounds = (*enemyIt)->getBounds();
                if (SDL_HasIntersection(&moonBounds, &enemyBounds))
                {
                    auto drop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
                    if (drop->load(renderer, "assets/Galaxy.png"))
                    {
                        drop->setPosition(enemyBounds.x, enemyBounds.y);
                        drop->setBounds(mapWidth, mapHeight);
                        drop->triggerSpawnPop(0.2f, 1.15f);
                        itemDrops.push_back(std::move(drop));
                    }
                    enemyIt = enemies.erase(enemyIt);
                }
                else
                {
                    ++enemyIt;
                }
            }
        }

        for (auto it = enemies.begin(); it != enemies.end();)
        {
            SDL_Rect enemyBounds = (*it)->getBounds();
            if (SDL_HasIntersection(&playerBounds, &enemyBounds))
            {
                auto drop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
                if (drop->load(renderer, "assets/Galaxy.png"))
                {
                    drop->setPosition(enemyBounds.x, enemyBounds.y);
                    drop->setBounds(mapWidth, mapHeight);
                    drop->triggerSpawnPop(0.2f, 1.25f);
                    itemDrops.push_back(std::move(drop));
                }

                // Spawn player fragments to heal back up
                const int baseDamage = 2 + ((currentWave - 1) / 3);
                const int damage = player->canTakeDamage() ? std::min(baseDamage, std::max(1, player->getHealth() - 1)) : 0;
                const int fragments = damage;
                const float scatterSpeed = 400.0f;
                for (int i = 0; i < fragments; ++i)
                {
                    auto healDrop = std::make_unique<ItemDrop>(SDL_Rect{0, 0, 0, 0});
                    if (healDrop->load(renderer, "assets/Asteroid.png"))
                    {
                        healDrop->setPosition(playerBounds.x, playerBounds.y);
                        healDrop->setBounds(mapWidth, mapHeight);
                        healDrop->setType(ItemDrop::Type::Heal, 1);

                        float angle = static_cast<float>(i) / fragments * 6.28318f;
                        healDrop->setVelocity(std::cos(angle) * scatterSpeed, std::sin(angle) * scatterSpeed);
                        healDrop->setPickupDelay(0.25f);
                        healDrop->triggerSpawnPop(0.2f, 1.35f);
                        itemDrops.push_back(std::move(healDrop));
                    }
                }

                if (player->canTakeDamage())
                {
                    player->takeDamage(damage);
                }
                it = enemies.erase(it);
            }
            else
            {
                ++it;
            }
        }

        if (player->getHealth() <= 0)
        {
            isRunning = false;
            return;
        }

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

            if (!(*it)->canBePicked())
            {
                ++it;
                continue;
            }

            if (SDL_HasIntersection(&playerBounds, &dropBounds))
            {
                if ((*it)->getType() == ItemDrop::Type::Heal)
                {
                    player->addHealth((*it)->getHealAmount());
                }
                else
                {
                    player->addScore(1);
                    addXP(1);
                }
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
                drop->getX() - (drop->getTexture()->getWidth() * drop->getScale() - drop->getTexture()->getWidth()) * 0.5,
                drop->getY() - (drop->getTexture()->getHeight() * drop->getScale() - drop->getTexture()->getHeight()) * 0.5,
                drop->getTexture()->getWidth() * drop->getScale(),
                drop->getTexture()->getHeight() * drop->getScale(),
                drop->getTexture()->getTexture());
        }

        for (const auto &enemy : enemies)
        {
            renderer->render(
                enemy->getX(),
                enemy->getY(),
                enemy->getBounds().w,
                enemy->getBounds().h,
                enemy->getTexture()->getTexture());
        }

        for (const auto &moon : moons)
        {
            renderer->render(
                moon->getBounds().x,
                moon->getBounds().y,
                moon->getBounds().w,
                moon->getBounds().h,
                moon->getTexture()->getTexture());
        }

        renderer->render(
            player->getX(),
            player->getY(),
            player->getTexture()->getWidth(),
            player->getTexture()->getHeight(),
            player->getTexture()->getTexture());

        renderHUD();
        if (upgradePending)
        {
            renderUpgradeOverlay();
        }

        SDL_RenderPresent(renderer->getRenderer());
    }
    void Game::renderHUD()
    {
        const int barWidth = 200;
        const int barHeight = 20;
        const float healthRatio = static_cast<float>(player->getHealth()) / static_cast<float>(player->getMaxHealth());
        int filledWidth = static_cast<int>(barWidth * std::max(0.0f, std::min(1.0f, healthRatio)));

        SDL_Rect backgroundRect{10, 10, barWidth, barHeight};
        SDL_SetRenderDrawBlendMode(renderer->getRenderer(), SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer->getRenderer(), 50, 50, 50, 200);
        SDL_RenderFillRect(renderer->getRenderer(), &backgroundRect);

        SDL_Rect fillRect{10, 10, filledWidth, barHeight};
        SDL_SetRenderDrawColor(renderer->getRenderer(), 200, 50, 50, 230);
        SDL_RenderFillRect(renderer->getRenderer(), &fillRect);

        Engine::Texture *hpLabel = new Engine::Texture("HP", renderer, {255, 255, 255, 255});
        renderer->render(
            14,
            12,
            hpLabel->getWidth(),
            hpLabel->getHeight(),
            hpLabel->getTexture());
        delete hpLabel;

        Engine::Texture *waveLabel = new Engine::Texture("Wave " + std::to_string(currentWave), renderer, {255, 255, 255, 255});
        renderer->render(
            10,
            40,
            waveLabel->getWidth(),
            waveLabel->getHeight(),
            waveLabel->getTexture());
        delete waveLabel;

        std::string xpText = "LVL " + std::to_string(level) + "  XP " + std::to_string(xp) + "/" + std::to_string(xpToNext);
        Engine::Texture *xpLabel = new Engine::Texture(xpText, renderer, {200, 200, 255, 255});
        renderer->render(
            10,
            70,
            xpLabel->getWidth(),
            xpLabel->getHeight(),
            xpLabel->getTexture());
        delete xpLabel;
    }

    void Game::addXP(int amount)
    {
        xp += amount;
        maybeLevelUp();
    }

    void Game::maybeLevelUp()
    {
        while (xp >= xpToNext)
        {
            xp -= xpToNext;
            level++;
            xpToNext += 3 + level;
            upgradePending = true;
            hoveredUpgradeIndex = 0;
            rollUpgradeOptions();
        }
    }

    void Game::rollUpgradeOptions()
    {
        upgradeOptions.clear();
        std::vector<UpgradeOption> pool = {
            {"Move Speed +20", UpgradeType::MoveSpeed},
            {"Max Health +1", UpgradeType::MaxHealth},
            {"Regen +0.2/s", UpgradeType::Regen},
            {"Add Moon", UpgradeType::Moon}};

        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(pool.begin(), pool.end(), gen);

        const int count = std::min(3, static_cast<int>(pool.size()));
        upgradeOptions.insert(upgradeOptions.end(), pool.begin(), pool.begin() + count);
    }

    void Game::applyUpgrade(const UpgradeOption &option)
    {
        switch (option.type)
        {
        case UpgradeType::MoveSpeed:
            player->addMoveSpeed(20.0);
            break;
        case UpgradeType::MaxHealth:
            player->addHealth(1);
            break;
        case UpgradeType::Regen:
            player->addRegen(0.2f);
            break;
        case UpgradeType::Moon:
        {
            auto moon = std::make_unique<Moon>(SDL_Rect{0, 0, 0, 0}, 70.0f + static_cast<float>(moons.size()) * 10.0f, 2.5f);
            if (moon->load(renderer, "assets/Asteroid2.png"))
            {
                moons.push_back(std::move(moon));
            }
            break;
        }
        }
    }

    void Game::renderUpgradeOverlay()
    {
        int w = atoi(config->get("window_width"));
        int h = atoi(config->get("window_height"));
        SDL_Rect overlayRect{0, 0, w, h};
        SDL_SetRenderDrawBlendMode(renderer->getRenderer(), SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer->getRenderer(), 0, 0, 0, 200);
        SDL_RenderFillRect(renderer->getRenderer(), &overlayRect);

        Engine::Texture *title = new Engine::Texture(
            "Choose an upgrade",
            renderer,
            {255, 255, 255, 255});
        renderer->render(
            (w - title->getWidth()) / 2,
            60,
            title->getWidth(),
            title->getHeight(),
            title->getTexture());
        delete title;

        Engine::Texture *hint = new Engine::Texture(
            "Click or press 1-3 / arrows / Enter",
            renderer,
            {200, 200, 220, 255});
        renderer->render(
            (w - hint->getWidth()) / 2,
            100,
            hint->getWidth(),
            hint->getHeight(),
            hint->getTexture());
        delete hint;

        if (hoveredUpgradeIndex >= static_cast<int>(upgradeOptions.size()))
        {
            hoveredUpgradeIndex = static_cast<int>(upgradeOptions.size()) - 1;
        }
        if (hoveredUpgradeIndex < 0 && !upgradeOptions.empty())
        {
            hoveredUpgradeIndex = 0;
        }

        for (size_t i = 0; i < upgradeOptions.size(); ++i)
        {
            SDL_Rect cardRect = getUpgradeOptionRect(i);
            const bool hovered = static_cast<int>(i) == hoveredUpgradeIndex;

            SDL_SetRenderDrawColor(renderer->getRenderer(), hovered ? 70 : 40, hovered ? 80 : 50, hovered ? 110 : 60, hovered ? 230 : 200);
            SDL_RenderFillRect(renderer->getRenderer(), &cardRect);

            SDL_SetRenderDrawColor(renderer->getRenderer(), hovered ? 150 : 100, hovered ? 180 : 120, 200, 255);
            SDL_RenderDrawRect(renderer->getRenderer(), &cardRect);

            std::string keyLabel = std::to_string(static_cast<int>(i) + 1);
            Engine::Texture *key = new Engine::Texture(keyLabel, renderer, hovered ? SDL_Color{240, 240, 255, 255} : SDL_Color{200, 200, 210, 255});
            renderer->render(
                cardRect.x + 16,
                cardRect.y + (cardRect.h - key->getHeight()) / 2,
                key->getWidth(),
                key->getHeight(),
                key->getTexture());
            delete key;

            Engine::Texture *option = new Engine::Texture(upgradeOptions[i].name, renderer, hovered ? SDL_Color{255, 255, 255, 255} : SDL_Color{210, 210, 220, 255});
            renderer->render(
                cardRect.x + 60,
                cardRect.y + (cardRect.h - option->getHeight()) / 2,
                option->getWidth(),
                option->getHeight(),
                option->getTexture());
            delete option;
        }
    }

    void Game::handleUpgradeInput(SDL_Event &event)
    {
        if (!upgradePending)
        {
            return;
        }

        if (event.type == SDL_MOUSEMOTION)
        {
            SDL_Point p{event.motion.x, event.motion.y};
            for (size_t i = 0; i < upgradeOptions.size(); ++i)
            {
                SDL_Rect rect = getUpgradeOptionRect(i);
                if (SDL_PointInRect(&p, &rect))
                {
                    hoveredUpgradeIndex = static_cast<int>(i);
                    break;
                }
            }
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
        {
            SDL_Point p{event.button.x, event.button.y};
            for (size_t i = 0; i < upgradeOptions.size(); ++i)
            {
                SDL_Rect rect = getUpgradeOptionRect(i);
                if (SDL_PointInRect(&p, &rect))
                {
                    selectUpgrade(i);
                    return;
                }
            }
        }
        else if (event.type == SDL_KEYDOWN && event.key.repeat == 0)
        {
            int choice = -1;
            if (event.key.keysym.sym == SDLK_1)
                choice = 0;
            else if (event.key.keysym.sym == SDLK_2)
                choice = 1;
            else if (event.key.keysym.sym == SDLK_3)
                choice = 2;

            if (choice >= 0)
            {
                selectUpgrade(static_cast<size_t>(choice));
                return;
            }

            int delta = 0;
            if (event.key.keysym.sym == SDLK_UP || event.key.keysym.sym == SDLK_LEFT)
                delta = -1;
            else if (event.key.keysym.sym == SDLK_DOWN || event.key.keysym.sym == SDLK_RIGHT)
                delta = 1;

            if (delta != 0 && !upgradeOptions.empty())
            {
                int count = static_cast<int>(upgradeOptions.size());
                hoveredUpgradeIndex = (hoveredUpgradeIndex + delta + count) % count;
            }

            if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER || event.key.keysym.sym == SDLK_SPACE)
            {
                if (hoveredUpgradeIndex >= 0 && hoveredUpgradeIndex < static_cast<int>(upgradeOptions.size()))
                {
                    selectUpgrade(static_cast<size_t>(hoveredUpgradeIndex));
                }
            }
        }
    }

    void Game::selectUpgrade(size_t index)
    {
        if (!upgradePending || index >= upgradeOptions.size())
        {
            return;
        }

        applyUpgrade(upgradeOptions[index]);
        upgradePending = false;
        upgradeOptions.clear();
        hoveredUpgradeIndex = 0;
        maybeLevelUp(); // handle overflow xp
    }

    SDL_Rect Game::getUpgradeOptionRect(size_t index) const
    {
        int w = atoi(config->get("window_width"));
        const int cardWidth = std::max(220, std::min(w - 160, 520));
        const int cardHeight = 80;
        const int startY = 150;
        const int spacing = 18;

        int x = (w - cardWidth) / 2;
        int y = startY + static_cast<int>(index) * (cardHeight + spacing);
        return SDL_Rect{x, y, cardWidth, cardHeight};
    }

    void Game::startWave(int wave)
    {
        if (!mapGenerator || !renderer || !config)
        {
            return;
        }

        const int mapWidth = atoi(config->get("window_width"));
        const int mapHeight = atoi(config->get("window_height"));

        if (wave == 1)
        {
            breakableBodies.clear();
            enemies.clear();

            MapGenerationResult generation = mapGenerator->generate(
                renderer,
                mapWidth,
                mapHeight,
                wave);

            breakableBodies = std::move(generation.breakableBodies);
            enemies = std::move(generation.enemies);
        }
        else
        {
            auto newEnemies = mapGenerator->generateEnemiesOnly(
                renderer,
                mapWidth,
                mapHeight,
                wave);
            enemies.insert(
                enemies.end(),
                std::make_move_iterator(newEnemies.begin()),
                std::make_move_iterator(newEnemies.end()));
        }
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
        enemies.clear();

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
