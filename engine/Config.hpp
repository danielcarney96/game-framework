#pragma once
#include <unordered_map>
#include <string>

namespace Engine
{
    class Config
    {
    public:
        Config();
        ~Config();

        void set(const char *key, const char *value);
        const char *get(const char *key) const;

    private:
        std::unordered_map<std::string, std::string> config;
    };
}
