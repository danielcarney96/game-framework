#include "Panel.hpp"
#include "../Renderer.hpp"

namespace Engine::UI
{
    void Panel::draw(SDL_Renderer *renderer, const SDL_Rect &rect, const PanelStyle &style)
    {
        if (!renderer)
        {
            return;
        }

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, style.fill.r, style.fill.g, style.fill.b, style.fill.a);
        SDL_RenderFillRect(renderer, &rect);

        if (style.drawBorder && style.border.a > 0 && style.borderSize > 0)
        {
            SDL_SetRenderDrawColor(renderer, style.border.r, style.border.g, style.border.b, style.border.a);
            for (int i = 0; i < style.borderSize; ++i)
            {
                SDL_Rect outline = rect;
                outline.x += i;
                outline.y += i;
                outline.w -= i * 2;
                outline.h -= i * 2;
                SDL_RenderDrawRect(renderer, &outline);
            }
        }
    }

    void Panel::draw(Renderer *renderer, const SDL_Rect &rect, const PanelStyle &style)
    {
        if (!renderer)
        {
            return;
        }

        draw(renderer->getRenderer(), rect, style);
    }
}
