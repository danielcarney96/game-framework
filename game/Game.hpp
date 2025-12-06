#pragma once

#include <memory>
#include <SDL.h>
#include "../engine/Renderer.hpp"
#include "../engine/Config.hpp"

namespace Game
{
    class Gameplay;

    class Game
    {
    public:
        Game();
        ~Game();

        bool init(const char *title);
        void clean();

        void handleEvents();
        void update(float deltaTime);
        void render();
        bool running() const;

    private:
        void handleWindowEvent(SDL_Event &event);

        SDL_Window *window;
        Engine::Renderer *renderer;
        Engine::Config *config;
        bool isRunning;

        std::unique_ptr<Gameplay> gameplay;
    };
}
