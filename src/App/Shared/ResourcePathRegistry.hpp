#pragma once

#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Core/Logging/LoggingAgent.hpp"

namespace App
{
class ResourcePathRegistry
    : public Core::Feature
    , public Core::LoggingAgent
    , public Core::HookingAgent
{
public:
    ResourcePathRegistry(const std::filesystem::path& aPreloadPath = {});

    Red::ResourcePath RegisterPath(std::string_view aPathStr);
    void RegisterPath(Red::ResourcePath aPath, std::string_view aPathStr);

    [[nodiscard]] std::string_view ResolvePath(Red::ResourcePath aPath);
    [[nodiscard]] std::string_view ResolvePathOrHash(Red::ResourcePath aPath);

protected:
    static constexpr size_t InitialPathMapSize = 500000;
    static constexpr size_t DefaultArenaSize = 4 * 1024 * 1024;

    struct PathStorage
    {
        void Reserve(size_t aSize);
        std::string_view Register(Red::ResourcePath aPath, std::string_view aStr);
        bool Contains(Red::ResourcePath aPath) const;
        std::string_view Resolve(Red::ResourcePath aPath);
        std::string_view AllocateString(std::string_view aStr);

        Core::Map<Red::ResourcePath, std::string_view> map;
        Core::Vector<Core::Vector<char>> chunks;
        size_t cursor{0};
    };

    struct SharedInstance
    {
        Red::SharedSpinLock lock;
        bool initialized{false};
        bool preloaded{false};
        PathStorage pathStorage;
        PathStorage hashStorage;
    };

    void OnBootstrap() override;
    static void OnEngineCreatePath(Red::ResourcePath* aPath, Red::StringView* aPathStr);

    inline static SharedInstance* s_instance;
    inline static std::filesystem::path s_preloadPath;
};
}
