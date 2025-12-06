#include "Background.hpp"

namespace Game
{
    bool Background::load(Engine::Renderer *renderer)
    {
        texture = new Engine::Texture("assets/new/BG-light.JPEG", renderer);
        if (texture == NULL)
        {
            return false;
        }

        return true;
    }

    void Background::render(Engine::Renderer *renderer, int w, int h)
    {
        for (int i = 0; i < w; i += texture->getWidth())
        {
            for (int j = 0; j < h; j += texture->getHeight())
            {
                SDL_Rect destRect = {i, j, texture->getWidth(), texture->getHeight()};

                renderer->render(i, j, texture->getWidth(), texture->getHeight(), texture->getTexture());
            }
        }
    }
}
