#include "Background.hpp"
#include "../engine/TextureManager.hpp"

namespace Game
{
    bool Background::load(SDL_Surface *screenSurface)
    {
        texture = Engine::TextureManager::loadSurface("assets/Background.png", screenSurface->format);

        if (texture == NULL)
        {
            return false;
        }

        return true;
    }

    void Background::render(SDL_Surface *screenSurface)
    {
        int textureW = texture->w;
        int textureH = texture->h;
        int screenW = screenSurface->w;
        int screenH = screenSurface->h;

        // Copy texture across screen
        for (int y = 0; y < screenH; y += textureH)
        {
            for (int x = 0; x < screenW; x += textureW)
            {
                SDL_Rect destRect = {x, y, textureW, textureH};
                SDL_BlitSurface(texture, NULL, screenSurface, &destRect);
            }
        }
    }
}
