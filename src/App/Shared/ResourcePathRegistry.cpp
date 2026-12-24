#include "ResourcePathRegistry.hpp"
#include "Red/Shared/ResourcePath.hpp"
#include "Red/Shared/SharedStorage.hpp"

namespace
{
constexpr auto SharedInstanceName = Red::CName("ResourcePathRegistryV5" BUILD_SUFFIX);
}

App::ResourcePathRegistry::ResourcePathRegistry(const std::filesystem::path& aPreloadPath)
{
    s_instance = Red::AcquireSharedInstance<SharedInstanceName, SharedInstance>();
    s_preloadPath = aPreloadPath;
}

void App::ResourcePathRegistry::OnBootstrap()
{
    std::unique_lock lock(s_instance->lock);

    if (!s_instance->initialized)
    {
        s_instance->initialized = true;
        s_instance->pathStorage.Reserve(InitialPathMapSize);

        HookAfter<Raw::ResourcePath::Create>(&OnEngineCreatePath);
    }

    if (!s_instance->preloaded && !s_preloadPath.empty() && std::filesystem::exists(s_preloadPath))
    {
        s_instance->preloaded = true;

        std::thread([lock = std::move(lock)]() {
            LogInfo("[ResourcePathRegistry] Loading metadata...");

            std::ifstream f(s_preloadPath);
            std::string s;
            while (std::getline(f, s))
            {
                s_instance->pathStorage.Register(Red::ResourcePath::HashSanitized(s.data()), s);
            }

            LogInfo("[ResourcePathRegistry] Loaded {} predefined hashes.", s_instance->pathStorage.map.size());
        }).detach();
    }
}

void App::ResourcePathRegistry::OnEngineCreatePath(Red::ResourcePath* aPath, Red::StringView* aPathStr)
{
    if (!aPath || !aPathStr || !*aPathStr)
    {
        return;
    }

    *aPath = Red::ResourcePath{aPathStr->Data(), aPathStr->Length()};

    {
        std::shared_lock _(s_instance->lock);
        if (s_instance->pathStorage.Contains(*aPath))
        {
            return;
        }
    }

    {
        std::unique_lock _(s_instance->lock);
        s_instance->pathStorage.Register(*aPath, {aPathStr->Data(), aPathStr->Length()});
    }
}

Red::ResourcePath App::ResourcePathRegistry::RegisterPath(std::string_view aPathStr)
{
    if (aPathStr.empty())
    {
        return {};
    }

    Red::ResourcePath path{aPathStr.data(), aPathStr.size()};
    RegisterPath(path, aPathStr);

    return path;
}

void App::ResourcePathRegistry::RegisterPath(Red::ResourcePath aPath, std::string_view aPathStr)
{
    if (!aPath || aPathStr.empty())
    {
        return;
    }

    {
        std::shared_lock _(s_instance->lock);
        if (s_instance->pathStorage.Contains(aPath))
        {
            return;
        }
    }

    {
        std::unique_lock _(s_instance->lock);
        s_instance->pathStorage.Register(aPath, aPathStr);
    }
}

std::string_view App::ResourcePathRegistry::ResolvePath(Red::ResourcePath aPath)
{
    if (!aPath)
    {
        return {};
    }

    std::shared_lock _(s_instance->lock);
    return s_instance->pathStorage.Resolve(aPath);
}

std::string_view App::ResourcePathRegistry::ResolvePathOrHash(Red::ResourcePath aPath)
{
    auto pathStr = ResolvePath(aPath);

    if (pathStr.empty())
    {
        {
            std::shared_lock _(s_instance->lock);
            pathStr = s_instance->hashStorage.Resolve(aPath);
        }

        if (pathStr.empty())
        {
            std::unique_lock _(s_instance->lock);
            pathStr = s_instance->hashStorage.Register(aPath, std::to_string(aPath.hash));
        }
    }

    return pathStr;
}

void App::ResourcePathRegistry::PathStorage::Reserve(size_t aSize)
{
    map.reserve(aSize);
}

std::string_view App::ResourcePathRegistry::PathStorage::Register(Red::ResourcePath aPath, std::string_view aStr)
{
    auto& entry = map[aPath];

    if (entry.empty())
    {
        entry = AllocateString(aStr);
    }

    return entry;
}

bool App::ResourcePathRegistry::PathStorage::Contains(Red::ResourcePath aPath) const
{
    return map.contains(aPath);
}

std::string_view App::ResourcePathRegistry::PathStorage::Resolve(Red::ResourcePath aPath)
{
    const auto it = map.find(aPath);

    if (it == map.end())
    {
        return {};
    }

    return it.value();
}

std::string_view App::ResourcePathRegistry::PathStorage::AllocateString(std::string_view aStr)
{
    const auto strSize = aStr.size();
    const auto dataSize = strSize + 1;

    if (chunks.empty() || cursor + dataSize > chunks.back().size())
    {
        chunks.emplace_back((std::max)(dataSize, DefaultArenaSize));
        cursor = 0;
    }

    auto* dataPtr = chunks.back().data() + cursor;
    cursor += dataSize;

    std::ranges::copy(aStr, dataPtr);
    dataPtr[strSize] = '\0';

    return {dataPtr, strSize};
}
