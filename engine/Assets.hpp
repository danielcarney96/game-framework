#pragma once

#include <string>

namespace Engine
{
    // Centralized asset path resolution. Uses the executable directory as base.
    class Assets
    {
    public:
        // Initialize base path (idempotent). Called automatically by Renderer.
        static void init();
        static void setBasePath(const std::string &path);
        static std::string getBasePath();
        static std::string resolve(const std::string &relative);

    private:
        static std::string basePath;
    };
}
