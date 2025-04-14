#include <iostream>
#include "engine/Window.hpp"

bool init()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("Failed to init SDL: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

int main(int argc, char *args[])
{
    if (!init())
    {
        exit(1);
    }

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                quit = true;
                break;
            default:
                break;
            }
        }
    }

    return 0;
}
