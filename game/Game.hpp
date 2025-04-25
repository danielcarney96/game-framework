#pragma once

#include <vector>
#include <SDL.h>
#include "Player.hpp"
#include "Background.hpp"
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
        SDL_Surface *screenSurface;
        Engine::Renderer *renderer;

        Player *player;
        Background *background;

        bool isRunning;
    };
}
