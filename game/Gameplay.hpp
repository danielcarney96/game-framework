#pragma once

#include <memory>
#include <vector>
#include <SDL.h>
#include "Player.hpp"
#include "Background.hpp"
#include "ItemDrop.hpp"
#include "BreakableBody.hpp"
#include "Enemy.hpp"
#include "Moon.hpp"
#include "MapGenerator.hpp"
#include "Upgrade.hpp"
#include "../engine/ui/OptionList.hpp"
#include "../engine/Config.hpp"

namespace Game
{
    class Gameplay
    {
    public:
        Gameplay();
        ~Gameplay();

        bool init(Engine::Renderer *renderer, Engine::Config *config);
        void handleEvent(SDL_Event &event);
        void update(float deltaTime);
        void render();
        bool isGameOver() const;

    private:
        struct UpgradeOption
        {
            std::string name;
            UpgradeType type;
        };

        void renderHUD();
        void startWave(int wave);
        void addXP(int amount);
        void maybeLevelUp();
        void rollUpgradeOptions();
        void applyUpgrade(const UpgradeOption &option);
        void renderUpgradeOverlay();
        void handleUpgradeInput(SDL_Event &event);
        void selectUpgrade(size_t index);
        void rebalanceMoons();
        void updatePlayer(float deltaTime);
        void updateEnemies(float deltaTime);
        void updateMoons(float deltaTime);
        void updateItemDrops(float deltaTime);
        void resolveCollisions();

        Engine::Renderer *renderer = nullptr;
        Engine::Config *config = nullptr;

        Player *player = nullptr;
        Background *background = nullptr;
        std::unique_ptr<MapGenerator> mapGenerator;
        std::vector<std::unique_ptr<ItemDrop>> itemDrops;
        std::vector<std::unique_ptr<BreakableBody>> breakableBodies;
        std::vector<std::unique_ptr<class Enemy>> enemies;
        std::vector<class Moon *> moons;

        bool gameOver = false;
        int currentWave = 1;
        const int maxWave = 10;
        int xp = 0;
        int xpToNext = 5;
        int level = 1;
        bool upgradePending = false;
        std::vector<UpgradeOption> upgradeOptions;
        Engine::UI::OptionList upgradeList{320, 90, 18};
    };
}
