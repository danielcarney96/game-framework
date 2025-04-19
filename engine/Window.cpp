#include "Window.hpp"

namespace Engine
{
    Window::Window(const char *title, int width, int height) : window(NULL)
    {
        window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            width,
            height,
            SDL_WINDOW_SHOWN);
    }

    Window::~Window()
    {
        if (!window)
        {
            return;
        }

        SDL_DestroyWindow(window);
        window = NULL;
    }

    SDL_Window *Window::getWindow() const
    {
        return window;
    }
}
