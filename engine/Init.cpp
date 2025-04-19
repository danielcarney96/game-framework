#include "Init.hpp"

namespace Engine
{
    int init(Uint32 flags)
    {
        return SDL_Init(flags);
    }
}
