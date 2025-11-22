#pragma once

#include <SDL.h>
#include <string>
#include <vector>
#include "../Renderer.hpp"
#include "Panel.hpp"

namespace Engine::UI
{
    struct OptionItem
    {
        std::string label;
        std::string keyLabel;
    };

    class OptionList
    {
    public:
        OptionList(int cardWidth = 300, int cardHeight = 80, int spacing = 16);

        void setItems(const std::vector<OptionItem> &items);
        void setLayout(int containerWidth, int startY);

        // Returns selected index or -1
        int handleEvent(const SDL_Event &event);
        void render(Renderer *renderer,
                    const SDL_Color &textColor,
                    const SDL_Color &mutedTextColor,
                    const PanelStyle &defaultStyle,
                    const PanelStyle &hoverStyle);

        int getHovered() const;
        void setHovered(int index);
        SDL_Rect getItemRect(size_t index) const;

    private:
        std::vector<OptionItem> items;
        int hoveredIndex = 0;
        int cardWidth;
        int cardHeight;
        int spacing;
        int containerWidth = 0;
        int startY = 0;
    };
}
