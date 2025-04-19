#pragma once

#include <SDL.h>

namespace Engine
{
    class Window
    {
    public:
        Window(const char *title, int width = 600, int height = 400);
        ~Window();

        SDL_Window *getWindow() const;

    private:
        SDL_Window *window;
    };
}
