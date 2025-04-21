#pragma once

#include <vector>
#include <SDL.h>
#include <SDL_image.h>
#include "Player.hpp"
#include "Background.hpp"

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

        Player *player;
        Background *background;

        bool isRunning;
    };
}
