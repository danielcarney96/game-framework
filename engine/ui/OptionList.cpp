#include "OptionList.hpp"
#include "../Texture.hpp"
#include <algorithm>

namespace Engine::UI
{
    OptionList::OptionList(int cardWidth, int cardHeight, int spacing)
        : cardWidth(cardWidth), cardHeight(cardHeight), spacing(spacing)
    {
    }

    void OptionList::setItems(const std::vector<OptionItem> &newItems)
    {
        items = newItems;
        if (items.empty())
        {
            hoveredIndex = -1;
        }
        else if (hoveredIndex < 0 || hoveredIndex >= static_cast<int>(items.size()))
        {
            hoveredIndex = 0;
        }
    }

    void OptionList::setLayout(int width, int y)
    {
        containerWidth = width;
        startY = y;
    }

    int OptionList::handleEvent(const SDL_Event &event)
    {
        if (items.empty() || containerWidth == 0)
        {
            return -1;
        }

        if (event.type == SDL_MOUSEMOTION)
        {
            SDL_Point p{event.motion.x, event.motion.y};
            for (size_t i = 0; i < items.size(); ++i)
            {
                SDL_Rect rect = getItemRect(i);
                if (SDL_PointInRect(&p, &rect))
                {
                    hoveredIndex = static_cast<int>(i);
                    break;
                }
            }
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
        {
            SDL_Point p{event.button.x, event.button.y};
            for (size_t i = 0; i < items.size(); ++i)
            {
                SDL_Rect rect = getItemRect(i);
                if (SDL_PointInRect(&p, &rect))
                {
                    return static_cast<int>(i);
                }
            }
        }
        else if (event.type == SDL_KEYDOWN && event.key.repeat == 0)
        {
            SDL_Keycode sym = event.key.keysym.sym;

            if (sym >= SDLK_1 && sym <= SDLK_9)
            {
                int numericIndex = static_cast<int>(sym - SDLK_1);
                if (numericIndex >= 0 && numericIndex < static_cast<int>(items.size()))
                {
                    return numericIndex;
                }
            }

            int delta = 0;
            if (sym == SDLK_UP || sym == SDLK_LEFT)
                delta = -1;
            else if (sym == SDLK_DOWN || sym == SDLK_RIGHT)
                delta = 1;

            if (delta != 0)
            {
                int count = static_cast<int>(items.size());
                hoveredIndex = (hoveredIndex + delta + count) % count;
            }

            if (sym == SDLK_RETURN || sym == SDLK_KP_ENTER || sym == SDLK_SPACE)
            {
                if (hoveredIndex >= 0 && hoveredIndex < static_cast<int>(items.size()))
                {
                    return hoveredIndex;
                }
            }
        }

        return -1;
    }

    void OptionList::render(Renderer *renderer,
                            const SDL_Color &textColor,
                            const SDL_Color &mutedTextColor,
                            const PanelStyle &defaultStyle,
                            const PanelStyle &hoverStyle)
    {
        if (!renderer)
        {
            return;
        }

        for (size_t i = 0; i < items.size(); ++i)
        {
            SDL_Rect rect = getItemRect(i);
            const bool hovered = static_cast<int>(i) == hoveredIndex;
            Panel::draw(renderer, rect, hovered ? hoverStyle : defaultStyle);

            SDL_Color keyColor = hovered ? textColor : mutedTextColor;
            Engine::Texture key(items[i].keyLabel, renderer, keyColor);
            renderer->render(
                rect.x + 16,
                rect.y + (rect.h - key.getHeight()) / 2,
                key.getWidth(),
                key.getHeight(),
                key.getTexture());

            SDL_Color labelColor = hovered ? textColor : mutedTextColor;
            Engine::Texture label(items[i].label, renderer, labelColor);
            renderer->render(
                rect.x + 60,
                rect.y + (rect.h - label.getHeight()) / 2,
                label.getWidth(),
                label.getHeight(),
                label.getTexture());
        }
    }

    int OptionList::getHovered() const
    {
        return hoveredIndex;
    }

    void OptionList::setHovered(int index)
    {
        if (items.empty())
        {
            hoveredIndex = -1;
            return;
        }

        hoveredIndex = std::clamp(index, 0, static_cast<int>(items.size()) - 1);
    }

    SDL_Rect OptionList::getItemRect(size_t index) const
    {
        SDL_Rect rect{0, 0, cardWidth, cardHeight};
        int x = (containerWidth - cardWidth) / 2;
        int y = startY + static_cast<int>(index) * (cardHeight + spacing);
        rect.x = x;
        rect.y = y;
        return rect;
    }
}
