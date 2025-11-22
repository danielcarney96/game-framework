#pragma once

#include <SDL.h>

namespace Engine
{
    class Renderer;

    namespace UI
    {
        struct PanelStyle
        {
            SDL_Color fill{0, 0, 0, 200};
            SDL_Color border{255, 255, 255, 255};
            int borderSize = 1;
            bool drawBorder = true;
        };

        class Panel
        {
        public:
            static void draw(SDL_Renderer *renderer, const SDL_Rect &rect, const PanelStyle &style);
            static void draw(Renderer *renderer, const SDL_Rect &rect, const PanelStyle &style);
        };
    }
}
