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
#include "Moon.hpp"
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
        enum class UpgradeType
        {
            MoveSpeed,
            MaxHealth,
            Regen,
            Moon
        };

        struct UpgradeOption
        {
            std::string name;
            UpgradeType type;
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
        std::vector<std::unique_ptr<class Moon>> moons;

        void renderHUD();
        void startWave(int wave);
        void addXP(int amount);
        void maybeLevelUp();
        void rollUpgradeOptions();
        void applyUpgrade(const UpgradeOption &option);
        void renderUpgradeOverlay();
        void handleUpgradeInput(SDL_Event &event);
        void selectUpgrade(size_t index);
        SDL_Rect getUpgradeOptionRect(size_t index) const;

        bool isRunning;
        int currentWave = 1;
        const int maxWave = 10;
        int xp = 0;
        int xpToNext = 5;
        int level = 1;
        bool upgradePending = false;
        std::vector<UpgradeOption> upgradeOptions;
        int hoveredUpgradeIndex = 0;
    };
}
