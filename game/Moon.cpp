#include "Moon.hpp"
#include <cmath>
#include "../engine/Texture.hpp"

namespace Game
{
    Moon::Moon(SDL_Rect texturePosition, float radius, float angularSpeed)
        : Engine::Entity(texturePosition), radius(radius), angle(0.0f), angularSpeed(angularSpeed)
    {
    }

    Moon::~Moon()
    {
        if (texture)
        {
            delete texture;
            texture = nullptr;
        }
    }

    bool Moon::load(Engine::Renderer *renderer, std::string path)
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

    void Moon::update(float deltaTime, Player *player)
    {
        if (!player || !texture)
        {
            return;
        }

        angle += angularSpeed * deltaTime;
        const float offsetAngle = baseAngle + angle;
        const float px = static_cast<float>(player->getX() + player->getTexture()->getWidth() * 0.5);
        const float py = static_cast<float>(player->getY() + player->getTexture()->getHeight() * 0.5);

        texturePosition.x = static_cast<int>(px + std::cos(offsetAngle) * radius - texture->getWidth() * 0.5f);
        texturePosition.y = static_cast<int>(py + std::sin(offsetAngle) * radius - texture->getHeight() * 0.5f);
    }

    SDL_Rect Moon::getBounds() const
    {
        return SDL_Rect{
            texturePosition.x,
            texturePosition.y,
            texture ? texture->getWidth() : 0,
            texture ? texture->getHeight() : 0};
    }

    void Moon::setOrbitPhase(float angle)
    {
        baseAngle = angle;
        this->angle = 0.0f;
    }

    void Moon::setRadius(float r)
    {
        radius = r;
    }
}
