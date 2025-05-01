#include "Config.hpp"

namespace Engine
{
    Config::Config()
    {
        config["window_width"] = "800";
        config["window_height"] = "600";
        config["fullscreen"] = "false";
    }

    Config::~Config()
    {
    }

    void Config::set(const char *key, const char *value)
    {
        config[key] = value;
    }

    const char *Config::get(const char *key) const
    {
        auto it = config.find(key);
        if (it != config.end())
        {
            return it->second.c_str();
        }
        return nullptr;
    }
}
