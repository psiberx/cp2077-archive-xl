#pragma once

#include "App/Extensions/ExtensionLoader.hpp"
#include "App/Extensions/GameContext.hpp"
#include "Core/Foundation/Feature.hpp"
#include "Core/Hooking/HookingAgent.hpp"
#include "Core/Logging/LoggingAgent.hpp"

namespace App
{
class ExtensionService
    : public Core::Feature
    , public Core::HookingAgent
    , public Core::LoggingAgent
{
public:
    explicit ExtensionService(const Core::SemVer& aProductVer, std::filesystem::path aBundleDir = {});

    void Configure();

protected:
    void OnBootstrap() override;
    void OnShutdown() override;

    Core::UniquePtr<ExtensionLoader> m_loader;
    std::filesystem::path m_bundleDir;
    Core::SharedPtr<GameContext> m_context;
    const Core::SemVer& m_productVer;
    std::mutex m_reloadMutex;
};
}
