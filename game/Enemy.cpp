#include "Enemy.hpp"
#include <cmath>
#include "../engine/Texture.hpp"

namespace Game
{
    Enemy::Enemy(SDL_Rect texturePosition, double speed)
        : Engine::Entity(texturePosition),
          positionX(texturePosition.x),
          positionY(texturePosition.y),
          speed(speed)
    {
    }

    Enemy::~Enemy()
    {
        if (texture)
        {
            delete texture;
            texture = nullptr;
        }
    }

    bool Enemy::load(Engine::Renderer *renderer, std::string path)
    {
        texture = new Engine::Texture(path, renderer);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->getWidth();
        texturePosition.h = texture->getHeight();

        return true;
    }

    void Enemy::updateTowardsPlayer(float deltaTime, double targetX, double targetY)
    {
        const double dx = targetX - positionX;
        const double dy = targetY - positionY;
        const double distSq = dx * dx + dy * dy;

        if (distSq > 0.0001)
        {
            const double invDist = 1.0 / std::sqrt(distSq);
            positionX += dx * invDist * speed * deltaTime;
            positionY += dy * invDist * speed * deltaTime;
        }

        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    void Enemy::setPosition(double x, double y)
    {
        positionX = x;
        positionY = y;
        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    SDL_Rect Enemy::getBounds() const
    {
        return SDL_Rect{
            static_cast<int>(positionX),
            static_cast<int>(positionY),
            texture ? texture->getWidth() : 0,
            texture ? texture->getHeight() : 0};
    }

    double Enemy::getX() const
    {
        return positionX;
    }

    double Enemy::getY() const
    {
        return positionY;
    }
}
