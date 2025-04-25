#pragma once

#include "SDL.h"
#include "../engine/Renderer.hpp"
#include "../engine/Texture.hpp"

namespace Game
{
    class Background
    {
    public:
        bool load(Engine::Renderer *renderer);
        void render(Engine::Renderer *renderer, int w, int h);

    private:
        Engine::Texture *texture;
    };
}
