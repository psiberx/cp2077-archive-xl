#pragma once

#include "App/Extensions/ExtensionBase.hpp"
#include "App/Extensions/GameContext.hpp"
#include "Core/Logging/LoggingAgent.hpp"

namespace App
{
class ExtensionLoader : public Core::LoggingAgent
{
public:
    ExtensionLoader(std::filesystem::path aBundleDir, std::wstring aConfigExt);

    template<class T, typename... Args>
    requires std::is_base_of_v<Extension, T>
    void Add(Args&&... aArgs)
    {
        auto module = Core::MakeShared<T>(std::forward<Args>(aArgs)...);

        if constexpr (std::is_base_of_v<ConfigurableExtension, T>)
            m_configurables.emplace_back(module);

        m_extensions.emplace_back(module);
    }

    void Configure(const Core::SharedPtr<GameContext>& aContext);
    void Load();
    void OnDepotReady();
    void OnTweakDBReady();
    void Unload();
    void Reload();

private:
    bool AddConfig(const std::filesystem::path& aPath, const Core::SharedPtr<GameContext>& aContext,
                   bool aSilent = false);
    bool ApplyContext(YAML::Node aNode, const Core::SharedPtr<GameContext>& aContext);

    Core::Vector<Core::SharedPtr<Extension>> m_extensions;
    Core::Vector<Core::SharedPtr<ConfigurableExtension>> m_configurables;
    std::filesystem::path m_bundleDir;
    std::wstring m_customConfigExt;
    bool m_loaded;
};
}
