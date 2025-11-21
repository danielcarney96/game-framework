#pragma once

#include <string>
#include <SDL.h>
#include "../engine/Entity.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    class ItemDrop : public Engine::Entity
    {
    public:
        ItemDrop(SDL_Rect texturePosition);
        ~ItemDrop();

        bool load(Engine::Renderer *renderer, std::string path);
        void handleEvent(SDL_Event &e);

        void update(float deltaTime) override;

        void setPosition(double x, double y);
        void setVelocity(double x, double y);
        void setBounds(int width, int height);
        void setPickupDelay(float seconds);
        SDL_Rect getBounds() const;
        float getAlpha() const;
        float getScale() const;
        void triggerSpawnPop(float durationSeconds = 0.25f, float startScale = 1.3f);
        bool canBePicked() const;

        double getX();
        double getY();

        enum class Type
        {
            Resource,
            Heal
        };

        void setType(Type type, int healAmount = 0);
        Type getType() const;
        int getHealAmount() const;

    private:
        double positionX, positionY;
        double velocityX = 0.0;
        double velocityY = 0.0;
        int mapWidth = 0;
        int mapHeight = 0;
        float alpha = 1.0f;
        float scale = 1.0f;
        float spawnDuration = 0.0f;
        float spawnTimer = 0.0f;
        float spawnStartScale = 1.0f;
        bool spawning = false;
        float ageSeconds = 0.0f;
        float pickupDelay = 0.0f;

        Type type = Type::Resource;
        int healAmount = 0;
    };
}
