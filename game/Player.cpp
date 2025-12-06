#include <iostream>
#include "Player.hpp"
#include "../engine/Texture.hpp"
#include <algorithm>
#include <memory>

namespace Game
{
    Player::Player(
        SDL_Rect texturePosition,
        double moveSpeed) : Engine::Entity(texturePosition),
                            moveSpeed(moveSpeed),
                            velocityX(0),
                            velocityY(0)
    {
        positionX = static_cast<float>(texturePosition.x);
        positionY = static_cast<float>(texturePosition.y);
    }

    Player::~Player()
    {
        if (texture)
        {
            delete texture;
        }
    }

    bool Player::load(Engine::Renderer *renderer)
    {
        texture = new Engine::Texture("assets/new/Planet.PNG", renderer);
        if (texture == NULL)
        {
            return false;
        }

        texturePosition.w = texture->getWidth();
        texturePosition.h = texture->getHeight();

        return true;
    }

    void Player::handleEvent(SDL_Event &e)
    {
        if (e.type == SDL_KEYDOWN && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
                keyUp = true;
                break;
            case SDLK_DOWN:
                keyDown = true;
                break;
            case SDLK_LEFT:
                keyLeft = true;
                break;
            case SDLK_RIGHT:
                keyRight = true;
                break;
            }
        }
        else if (e.type == SDL_KEYUP && e.key.repeat == 0)
        {
            switch (e.key.keysym.sym)
            {
            case SDLK_UP:
                keyUp = false;
                break;
            case SDLK_DOWN:
                keyDown = false;
                break;
            case SDLK_LEFT:
                keyLeft = false;
                break;
            case SDLK_RIGHT:
                keyRight = false;
                break;
            }
        }
    }

    void Player::clearMovementInput()
    {
        keyUp = false;
        keyDown = false;
        keyLeft = false;
        keyRight = false;
        velocityX = 0.0;
        velocityY = 0.0;
    }

    void Player::update(float deltaTime)
    {
        velocityY = 0;
        if (keyUp)
            velocityY -= moveSpeed;
        if (keyDown)
            velocityY += moveSpeed;

        velocityX = 0;
        if (keyLeft)
            velocityX -= moveSpeed;
        if (keyRight)
            velocityX += moveSpeed;

        // Normalize diagonal movement (prevent moving faster diagonally)
        if (velocityX != 0 && velocityY != 0)
        {
            velocityX *= 0.7071f;
            velocityY *= 0.7071f;
        }

        positionX += velocityX * deltaTime;
        positionY += velocityY * deltaTime;

        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);

        updateInvulnerability(deltaTime);
        applyRegen(deltaTime);
    }

    void Player::wrapPosition(int mapWidth, int mapHeight)
    {
        if (!texture)
        {
            return;
        }

        const int playerWidth = texture->getWidth();
        const int playerHeight = texture->getHeight();

        // Wrap horizontally
        if (positionX + playerWidth < 0)
        {
            positionX = static_cast<double>(mapWidth);
        }
        else if (positionX > mapWidth)
        {
            positionX = static_cast<double>(-playerWidth);
        }

        // Wrap vertically
        if (positionY + playerHeight < 0)
        {
            positionY = static_cast<double>(mapHeight);
        }
        else if (positionY > mapHeight)
        {
            positionY = static_cast<double>(-playerHeight);
        }

        texturePosition.x = static_cast<int>(positionX);
        texturePosition.y = static_cast<int>(positionY);
    }

    Uint64 Player::getScore() const
    {
        return score;
    }

    int Player::getHealth() const
    {
        return health;
    }

    int Player::getMaxHealth() const
    {
        return maxHealth;
    }

    void Player::takeDamage(int amount)
    {
        if (!canTakeDamage())
        {
            return;
        }

        health -= amount;
        if (health < 0)
        {
            health = 0;
        }
        invulnTimer = invulnDuration;
    }

    void Player::addScore(Uint64 score)
    {
        this->score += score;
    }

    void Player::removeScore(Uint64 score)
    {
        this->score -= score;
    }

    void Player::addHealth(int amount)
    {
        health += amount;
        if (health > maxHealth)
        {
            health = maxHealth;
        }
    }

    void Player::addRegen(float amount)
    {
        regenPerSecond += amount;
    }

    void Player::applyRegen(float deltaTime)
    {
        if (regenPerSecond > 0.0f && health < maxHealth)
        {
            regenAccumulator += regenPerSecond * deltaTime;
            int heal = static_cast<int>(regenAccumulator);
            if (heal > 0)
            {
                addHealth(heal);
                regenAccumulator -= heal;
            }
        }
    }

    void Player::addMoveSpeed(double amount)
    {
        moveSpeed += amount;
    }

    double Player::getMoveSpeed() const
    {
        return moveSpeed;
    }

    double Player::getX() const
    {
        return positionX;
    }

    double Player::getY() const
    {
        return positionY;
    }

    bool Player::canTakeDamage() const
    {
        return invulnTimer <= 0.0f;
    }

    void Player::updateInvulnerability(float deltaTime)
    {
        if (invulnTimer > 0.0f)
        {
            invulnTimer -= deltaTime;
            if (invulnTimer < 0.0f)
            {
                invulnTimer = 0.0f;
            }
        }
    }

    UpgradeEffect *Player::addUpgrade(std::unique_ptr<UpgradeEffect> upgrade)
    {
        UpgradeEffect *raw = upgrade.get();
        upgrades.push_back(std::move(upgrade));
        return raw;
    }

    bool Player::hasUpgrade(UpgradeType type) const
    {
        return std::any_of(
            upgrades.begin(),
            upgrades.end(),
            [type](const std::unique_ptr<UpgradeEffect> &u)
            { return u && u->getType() == type; });
    }

    const std::vector<std::unique_ptr<UpgradeEffect>> &Player::getUpgrades() const
    {
        return upgrades;
    }
}
