#pragma once

#include <vector>
#include <SDL.h>
#include "Player.hpp"
#include "Background.hpp"
#include "ItemDrop.hpp"
#include "../engine/Renderer.hpp"

namespace Game
{
    class Game
    {
    public:
        Game();
        ~Game();

        bool init(const char *title, int width, int height);
        void clean();

        void handleEvents();
        void update(float deltaTime);
        void render();
        bool running() const;

    private:
        SDL_Window *window;
        Engine::Renderer *renderer;

        Player *player;
        Background *background;
        ItemDrop *itemDrop;

        bool isRunning;
    };
}
