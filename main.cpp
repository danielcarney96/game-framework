#include <iostream>
#include <SDL_image.h>
#include "game/Game.hpp"

int main(int argc, char *args[])
{
    Game::Game *game = new Game::Game();

    if (!game->init("Hello", 600, 400))
    {
        game->clean();
        exit(1);
    }

    int lastTicks = SDL_GetTicks64();

    while (game->running())
    {
        game->handleEvents();

        // Calculate ticks
        int nowTicks = SDL_GetTicks64();
        float deltaTime = (nowTicks - lastTicks) * 0.001;
        lastTicks = nowTicks;

        game->update(deltaTime);
        game->render();
    }

    return 0;
}
