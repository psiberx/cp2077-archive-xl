#include "ExtensionLoader.hpp"
#include "App/Utils/Str.hpp"

App::ExtensionLoader::ExtensionLoader(std::filesystem::path aBundleDir, std::wstring aConfigExt)
    : m_bundleDir(std::move(aBundleDir))
    , m_customConfigExt(std::move(aConfigExt))
    , m_loaded(false)
{
}

void App::ExtensionLoader::Configure(const Core::SharedPtr<GameContext>& aContext)
{
    if (m_configurables.empty())
        return;

    try
    {
        LogInfo("Discovering archive extensions...");

        for (const auto& extension : m_configurables)
        {
            extension->ResetConfigs();
        }

        Core::Vector<std::filesystem::path> configDirs;
        Core::Vector<std::filesystem::path> configFiles;

        {
            auto depot = Red::ResourceDepot::Get();

            for (const auto& group : depot->groups | std::views::reverse)
            {
                if (group.scope == Red::ArchiveScope::Mod || group.scope == Red::ArchiveScope::PatchExtra)
                {
                    if (group.basePath.Length() > 0)
                    {
                        configDirs.emplace_back(Str::Widen(group.basePath.c_str()));
                    }
                    else
                    {
                        for (const auto& archive : group.archives)
                        {
                            configFiles.emplace_back(Str::Widen(archive.path.c_str()) + m_customConfigExt);
                        }
                    }
                }
            }
        }

        if (!m_bundleDir.empty())
        {
            if (std::find(configDirs.begin(), configDirs.end(), m_bundleDir) == configDirs.end())
            {
                configDirs.insert(configDirs.begin(), m_bundleDir);
            }
        }

        bool foundAny = false;
        bool successAll = true;
        std::error_code error;

        for (const auto& configDir : configDirs)
        {
            if (!std::filesystem::exists(configDir, error))
                continue;

            auto configDirIt = std::filesystem::recursive_directory_iterator(
                configDir, std::filesystem::directory_options::follow_directory_symlink);

            for (const auto& entry : configDirIt)
            {
                if (entry.is_regular_file() && entry.path().extension() == m_customConfigExt)
                {
                    successAll &= AddConfig(entry.path(), aContext, configDir == m_bundleDir);
                    foundAny = true;
                }
            }
        }

        for (const auto& configFile : configFiles)
        {
            if (!std::filesystem::exists(configFile, error))
                continue;

            successAll &= AddConfig(configFile, aContext);
            foundAny = true;
        }

        if (foundAny)
        {
            if (successAll)
                LogInfo("All archive extensions loaded.");
            else
                LogWarning("Archive extensions are loaded with issues.");
        }
        else
        {
            LogInfo("No archive extensions found.");
        }
    }
    catch (const std::exception& ex)
    {
        LogError(ex.what());
    }
    catch (...)
    {
        LogError("An unknown error occurred while discovering archive extensions.");
    }
}

bool App::ExtensionLoader::AddConfig(const std::filesystem::path& aPath, const Core::SharedPtr<GameContext>& aContext,
                                     bool aSilent)
{
    bool success = true;

    try
    {
        if (!aSilent)
        {
            LogInfo("Loading \"{}\"...", aPath.filename().string());
        }

        std::ifstream file(aPath);

        if (!file)
        {
            throw std::runtime_error("Can't read extension file.");
        }

        const auto name = aPath.filename().string();
        auto config = YAML::Load(file);

        if (ApplyContext(config, aContext))
        {
            for (const auto& extension : m_configurables)
            {
                success &= extension->AddConfig(name, config);
            }
        }
    }
    catch (const std::exception& ex)
    {
        LogError("{}: {}", aPath.filename().string(), ex.what());
        success = false;
    }
    catch (...)
    {
        LogError("{}: An unknown error occurred.", aPath.filename().string());
        success = false;
    }

    return success;
}

bool App::ExtensionLoader::ApplyContext(YAML::Node aNode, const Core::SharedPtr<GameContext>& aContext)
{
    static constexpr auto GameConditionKey = "$game";
    static constexpr auto DLCConditionKey = "$dlc";
    static YAML::Node UndefinedNode{YAML::NodeType::Undefined};

    if (aNode.IsMap())
    {
        if (const auto& gameNode = aNode[GameConditionKey]; gameNode.IsDefined())
        {
            if (!gameNode.IsScalar() || !aContext->CheckGameVersion(gameNode.Scalar()))
            {
                return false;
            }
        }

        if (const auto& dlcNode = aNode[DLCConditionKey]; dlcNode.IsDefined())
        {
            if (!dlcNode.IsScalar() || !aContext->CheckInstalledDLC(dlcNode.Scalar()))
            {
                return false;
            }
        }

        for (auto&& subNode : aNode)
        {
            if (!ApplyContext(subNode.second, aContext))
            {
                subNode.second = YAML::Null;
            }
        }
    }
    else if (aNode.IsSequence())
    {
        for (auto i = 0; i < aNode.size(); ++i)
        {
            if (!ApplyContext(aNode[i], aContext))
            {
                aNode[i] = YAML::Null;
            }
        }
    }

    return true;
}

void App::ExtensionLoader::Load()
{
    if (m_loaded)
        return;

    for (const auto& extension : m_extensions)
    {
        try
        {
            extension->Load();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
            extension->Unload();
        }
        catch (...)
        {
            LogError("[{}] Failed to load. An unknown error has occurred.", extension->GetName());
            extension->Unload();
        }
    }

    for (const auto& extension : m_configurables)
    {
        try
        {
            extension->Configure();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
        }
        catch (...)
        {
            LogError("[{}] Failed to configure. An unknown error has occurred.", extension->GetName());
        }
    }

    for (const auto& extension : m_configurables)
    {
        try
        {
            extension->PostConfigure();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
        }
        catch (...)
        {
            LogError("[{}] Failed to configure. An unknown error has occurred.", extension->GetName());
        }
    }

    m_loaded = true;
}

void App::ExtensionLoader::OnDepotReady()
{
    if (!m_loaded)
        return;

    for (const auto& extension : m_extensions)
    {
        try
        {
            extension->OnDepotReady();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
            extension->Unload();
        }
        catch (...)
        {
            LogError("[{}] Failed to apply post load effects. An unknown error has occurred.", extension->GetName());
            extension->Unload();
        }
    }
}

void App::ExtensionLoader::OnTweakDBReady()
{
    if (!m_loaded)
        return;

    for (const auto& extension : m_extensions)
    {
        try
        {
            extension->OnTweakDBReady();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
            extension->Unload();
        }
        catch (...)
        {
            LogError("[{}] Failed to apply TweakDB changes. An unknown error has occurred.", extension->GetName());
            extension->Unload();
        }
    }
}

void App::ExtensionLoader::Unload()
{
    if (!m_loaded)
        return;

    for (const auto& extension : m_extensions)
    {
        try
        {
            extension->Unload();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
        }
        catch (...)
        {
            LogError("[{}] Failed to unload. An unknown error has occurred.", extension->GetName());
        }
    }

    m_loaded = false;
}

void App::ExtensionLoader::Reload()
{
    if (!m_loaded)
        return;

    for (const auto& extension : m_configurables)
    {
        try
        {
            extension->Configure();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
        }
        catch (...)
        {
            LogError("[{}] Failed to configure. An unknown error has occurred.", extension->GetName());
        }
    }

    for (const auto& extension : m_configurables)
    {
        try
        {
            extension->PostConfigure();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
        }
        catch (...)
        {
            LogError("[{}] Failed to configure. An unknown error has occurred.", extension->GetName());
        }
    }

    for (const auto& extension : m_configurables)
    {
        try
        {
            extension->Reload();
        }
        catch (const std::exception& ex)
        {
            LogError("[{}] {}", extension->GetName(), ex.what());
            extension->Unload();
        }
        catch (...)
        {
            LogError("[{}] Failed to reload. An unknown error has occurred.", extension->GetName());
            extension->Unload();
        }
    }
}
