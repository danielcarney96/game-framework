#include "Game.hpp"
#include <SDL_image.h>
#include <random>
#include <algorithm>
#include <cmath>
#include <memory>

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

        std::vector<Engine::UI::OptionItem> items;
        items.reserve(upgradeOptions.size());
        for (size_t i = 0; i < upgradeOptions.size(); ++i)
        {
            items.push_back({upgradeOptions[i].name, std::to_string(static_cast<int>(i) + 1)});
        }
        upgradeList.setItems(items);
        upgradeList.setHovered(0);
    }

    void Game::applyUpgrade(const UpgradeOption &option)
    {
        switch (option.type)
        {
        case UpgradeType::MoveSpeed:
            player->addUpgrade(std::make_unique<BasicUpgrade>(UpgradeType::MoveSpeed, option.name));
            player->addMoveSpeed(20.0);
            break;
        case UpgradeType::MaxHealth:
            player->addUpgrade(std::make_unique<BasicUpgrade>(UpgradeType::MaxHealth, option.name));
            player->addHealth(1);
            break;
        case UpgradeType::Regen:
            player->addUpgrade(std::make_unique<BasicUpgrade>(UpgradeType::Regen, option.name));
            player->addRegen(0.2f);
            break;
        case UpgradeType::Moon:
        {
            constexpr float moonRadius = 90.0f;
            auto moon = std::make_unique<Moon>(SDL_Rect{0, 0, 0, 0}, moonRadius, 2.5f);
            if (moon->load(renderer, "assets/Asteroid2.png"))
            {
                Moon *moonPtr = moon.get();
                player->addUpgrade(std::move(moon));
                moons.push_back(moonPtr);
                rebalanceMoons();
            }
            break;
        }
        }
    }

    void Game::rebalanceMoons()
    {
        if (moons.empty())
        {
            return;
        }

        const float twoPi = 6.28318530718f;
        const float step = twoPi / static_cast<float>(moons.size());
        constexpr float moonRadius = 90.0f;
        for (size_t i = 0; i < moons.size(); ++i)
        {
            if (moons[i])
            {
                moons[i]->setOrbitPhase(step * static_cast<float>(i));
                moons[i]->setRadius(moonRadius);
            }
        }
    }

    void Game::renderUpgradeOverlay()
    {
        int w = atoi(config->get("window_width"));
        int h = atoi(config->get("window_height"));
        upgradeList.setLayout(w, 150);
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

        Engine::UI::PanelStyle defaultStyle{{40, 50, 60, 200}, {100, 120, 150, 255}, 1, true};
        Engine::UI::PanelStyle hoverStyle{{70, 80, 110, 230}, {150, 180, 200, 255}, 2, true};
        SDL_Color textColor{255, 255, 255, 255};
        SDL_Color mutedText{210, 210, 220, 255};

        upgradeList.render(renderer, textColor, mutedText, defaultStyle, hoverStyle);
    }

    void Game::handleUpgradeInput(SDL_Event &event)
    {
        if (!upgradePending)
        {
            return;
        }

        int w = atoi(config->get("window_width"));
        upgradeList.setLayout(w, 150);

        int choice = upgradeList.handleEvent(event);
        if (choice >= 0 && choice < static_cast<int>(upgradeOptions.size()))
        {
            selectUpgrade(static_cast<size_t>(choice));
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
        upgradeList.setItems({});
        maybeLevelUp(); // handle overflow xp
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
        moons.clear();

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
