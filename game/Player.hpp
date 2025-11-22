#pragma once

#include <SDL.h>
#include <vector>
#include <memory>
#include "../engine/Entity.hpp"
#include "Upgrade.hpp"

namespace Game
{
    class Player : public Engine::Entity
    {
    public:
        Player(SDL_Rect texturePosition, double moveSpeed);
        ~Player();

        bool load(Engine::Renderer *renderer);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;
        void wrapPosition(int mapWidth, int mapHeight);

        Uint64 getScore() const;
        void addScore(Uint64 score);
        void removeScore(Uint64 score);
        void addHealth(int amount);
        void addRegen(float amount);
        void applyRegen(float deltaTime);
        void addMoveSpeed(double amount);
        double getMoveSpeed() const;

        int getHealth() const;
        int getMaxHealth() const;
        void takeDamage(int amount);
        bool canTakeDamage() const;
        void updateInvulnerability(float deltaTime);

        double getX() const;
        double getY() const;
        void clearMovementInput();
        UpgradeEffect *addUpgrade(std::unique_ptr<UpgradeEffect> upgrade);
        bool hasUpgrade(UpgradeType type) const;
        const std::vector<std::unique_ptr<UpgradeEffect>> &getUpgrades() const;

    private:
        double moveSpeed, velocityX, velocityY, positionX, positionY;

        int health = 5;
        int maxHealth = 5;
        Uint64 score = 0;
        float regenPerSecond = 0.0f;

        float invulnTimer = 0.0f;
        const float invulnDuration = 0.75f;
        float regenAccumulator = 0.0f;

        bool keyUp = false;
        bool keyDown = false;
        bool keyLeft = false;
        bool keyRight = false;

        std::vector<std::unique_ptr<UpgradeEffect>> upgrades;
    };
}
