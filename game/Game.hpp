#pragma once

#include <memory>
#include <string>
#include <vector>
#include <SDL.h>
#include "Player.hpp"
#include "Background.hpp"
#include "ItemDrop.hpp"
#include "BreakableBody.hpp"
#include "Enemy.hpp"
#include "MapGenerator.hpp"
#include "../engine/Renderer.hpp"
#include "../engine/Config.hpp"

namespace Game
{
    class Game
    {
    public:
        Game();
        ~Game();

        bool init(const char *title);
        void clean();

        void handleEvents();
        void update(float deltaTime);
        void render();
        bool running() const;

    private:
        struct ShopItem
        {
            std::string name;
            Uint64 cost;
        };

        SDL_Window *window;
        Engine::Renderer *renderer;
        Engine::Config *config;

        Player *player;
        Background *background;
        std::unique_ptr<MapGenerator> mapGenerator;
        std::vector<std::unique_ptr<ItemDrop>> itemDrops;
        std::vector<std::unique_ptr<BreakableBody>> breakableBodies;
        std::vector<std::unique_ptr<class Enemy>> enemies;

        bool isShopOpen = false;
        std::vector<ShopItem> shopItems;

        void handleShopPurchase(int index);
        void renderShopOverlay();
        void renderHUD();
        void startWave(int wave);

        bool isRunning;
        int currentWave = 1;
        const int maxWave = 10;
    };
}
