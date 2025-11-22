#pragma once

#include <string>

namespace Game
{
    enum class UpgradeType
    {
        MoveSpeed,
        MaxHealth,
        Regen,
        Moon
    };

    class UpgradeEffect
    {
    public:
        virtual ~UpgradeEffect() = default;
        virtual UpgradeType getType() const = 0;
        virtual std::string getName() const { return ""; }
    };

    class BasicUpgrade : public UpgradeEffect
    {
    public:
        BasicUpgrade(UpgradeType type, std::string name)
            : type(type), name(std::move(name)) {}

        UpgradeType getType() const override { return type; }
        std::string getName() const override { return name; }

    private:
        UpgradeType type;
        std::string name;
    };
}
