#pragma once

#include <memory>
#include <vector>
#include <SDL.h>
#include "Player.hpp"
#include "Background.hpp"
#include "ItemDrop.hpp"
#include "BreakableBody.hpp"
#include "MapGenerator.hpp"
#include "../engine/Renderer.hpp"
#include "../engine/Config.hpp"

namespace Game
{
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
        SDL_Window *window;
        Engine::Renderer *renderer;
        Engine::Config *config;

        Player *player;
        Background *background;
        std::unique_ptr<MapGenerator> mapGenerator;
        std::vector<std::unique_ptr<ItemDrop>> itemDrops;
        std::vector<std::unique_ptr<BreakableBody>> breakableBodies;

        bool isRunning;
    };
}
