#include "Assets.hpp"
#include <SDL.h>
#include <filesystem>

namespace Engine
{
    std::string Assets::basePath;

    void Assets::init()
    {
        if (!basePath.empty())
        {
            return;
        }

        char *raw = SDL_GetBasePath();
        if (raw)
        {
            basePath = raw;
            SDL_free(raw);
        }
        else
        {
            basePath = "./";
        }
    }

    void Assets::setBasePath(const std::string &path)
    {
        basePath = path;
    }

    std::string Assets::getBasePath()
    {
        if (basePath.empty())
        {
            init();
        }
        return basePath;
    }

    std::string Assets::resolve(const std::string &relative)
    {
        namespace fs = std::filesystem;

        const fs::path base = getBasePath();
        const fs::path rel = relative;

        // Try base/relative
        fs::path candidate = base / rel;
        if (fs::exists(candidate))
        {
            return candidate.string();
        }

        // Try base/../relative (useful when the binary is in build/)
        candidate = base / ".." / rel;
        if (fs::exists(candidate))
        {
            return candidate.lexically_normal().string();
        }

        // Fall back to relative to current working directory
        candidate = fs::path("./") / rel;
        return candidate.lexically_normal().string();
    }
}
