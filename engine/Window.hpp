#pragma once

#include <SDL.h>

namespace Engine
{
    class Window
    {
    public:
        Window(int width, int height, const char *title);
        ~Window();

        SDL_Window *getWindow() const;

    private:
        SDL_Window *window;
    };
}
