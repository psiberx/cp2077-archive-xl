#include "Extension.hpp"
#include "App/Extensions/ResourceMeta/Extension.hpp"
#include "App/Shared/ResourcePathRegistry.hpp"
#include "Core/Facades/Container.hpp"
#include "Red/Shared/ResourceLoader.hpp"

namespace
{
constexpr auto ExtensionName = "ResourceManager";
}

std::string_view App::ResourceLinkExtension::GetName()
{
    return ExtensionName;
}

bool App::ResourceLinkExtension::Load()
{
    Hook<Raw::ResourceLoader::SchedulingLoadingJobs>(&OnLoaderResourceRequest).OrThrow();
    Hook<Raw::ResourceDepot::RequestResource>(&OnDepotResourceRequest).OrThrow();
    Hook<Raw::ResourceDepot::CheckResource>(&OnDepotResourceCheck).OrThrow();

    return true;
}

bool App::ResourceLinkExtension::Unload()
{
    Unhook<Raw::ResourceLoader::LoadAsync>();
    Unhook<Raw::ResourceDepot::RequestResource>();
    Unhook<Raw::ResourceDepot::CheckResource>();

    return true;
}

void App::ResourceLinkExtension::Configure()
{
    std::scoped_lock _(s_linksLock, s_copiesLock, s_mappingsLock);

    s_mappings.clear();
    s_copies.clear();
    s_links.clear();

    auto depot = Red::ResourceDepot::Get();

    Core::Map<Red::ResourcePath, Red::ResourcePath> finalCopies;
    Core::Map<Red::ResourcePath, Red::ResourcePath> finalLinks;
    Core::Map<Red::ResourcePath, std::string> knownPaths;
    Core::Set<Red::ResourcePath> invalidPaths;

    for (auto& config : m_configs)
    {
        for (const auto& [targetPath, copyPaths] : config.copies)
        {
            for (const auto& copyPath : ResourceMetaExtension::ExpandList(copyPaths))
            {
                if (copyPath == targetPath)
                {
                    if (!invalidPaths.contains(copyPath))
                    {
                        LogError("[{}] Copy \"{}\" points to itself.", ExtensionName, config.paths[copyPath]);
                        invalidPaths.insert(copyPath);
                    }
                    continue;
                }

                if (Raw::ResourceDepot::CheckResource(depot, copyPath))
                {
                    if (!invalidPaths.contains(copyPath))
                    {
                        LogError("[{}] Copy \"{}\" is an existing resource.", ExtensionName, config.paths[copyPath]);
                        invalidPaths.insert(copyPath);
                    }
                    continue;
                }

                finalCopies[copyPath] = targetPath;
                knownPaths[copyPath] = config.paths[copyPath];
            }

            knownPaths[targetPath] = config.paths[targetPath];
        }
    }

    for (auto& config : m_configs)
    {
        for (const auto& [targetPath, linkPaths] : config.links)
        {
            for (const auto& linkPath : ResourceMetaExtension::ExpandList(linkPaths))
            {
                if (linkPath == targetPath)
                {
                    if (!invalidPaths.contains(linkPath))
                    {
                        LogError("[{}] Link \"{}\" points to itself.", ExtensionName, config.paths[linkPath]);
                        invalidPaths.insert(linkPath);
                    }
                    continue;
                }

                if (Raw::ResourceDepot::CheckResource(depot, linkPath) || finalCopies.contains(linkPath))
                {
                    if (!invalidPaths.contains(linkPath))
                    {
                        LogError("[{}] Link \"{}\" is an existing resource.", ExtensionName, config.paths[linkPath]);
                        invalidPaths.insert(linkPath);
                    }
                    continue;
                }

                // TODO: Warn about redefinitions?

                finalLinks[linkPath] = targetPath;
                knownPaths[linkPath] = config.paths[linkPath];
            }

            knownPaths[targetPath] = config.paths[targetPath];
        }
    }

    Core::Set<Red::ResourcePath> cyclicLinks;

    for (auto link = finalLinks.begin(); link != finalLinks.end();)
    {
        const auto& linkPath = link->first;
        auto targetPath = link->second;
        auto isCyclic = false;

        Core::Set<Red::ResourcePath> hops;
        hops.insert(linkPath);
        hops.insert(targetPath);

        while (true)
        {
            const auto& next = finalLinks.find(targetPath);

            if (next == finalLinks.end())
                break;

            targetPath = next->second;

            if (hops.contains(targetPath))
            {
                isCyclic = true;
                break;
            }

            hops.insert(targetPath);
        }

        if (isCyclic)
        {
            cyclicLinks.insert(linkPath);
        }
        else
        {
            link.value() = targetPath;
        }

        ++link;
    }

    for (const auto& linkPath : cyclicLinks)
    {
        if (!invalidPaths.contains(linkPath))
        {
            LogError("[{}] Link \"{}\" is cyclic.", ExtensionName, knownPaths[linkPath]);
            invalidPaths.insert(linkPath);
        }

        finalLinks.erase(linkPath);
    }

    for (auto link = finalLinks.begin(); link != finalLinks.end();)
    {
        const auto& linkPath = link->first;
        const auto& targetPath = link->second;

        if (!Raw::ResourceDepot::CheckResource(depot, targetPath) && !finalCopies.contains(targetPath))
        {
            if (!invalidPaths.contains(targetPath))
            {
                LogError(R"([{}] Link "{}" points to a non-existent resource "{}".)",
                         ExtensionName, knownPaths[linkPath], knownPaths[targetPath]);
                invalidPaths.insert(targetPath);
            }

            link = finalLinks.erase(link);
            continue;
        }

        ++link;
    }

    auto resourcePathRegistry = Core::Resolve<ResourcePathRegistry>();
    for (const auto& [knownPath, knownPathStr] : knownPaths)
    {
        resourcePathRegistry->RegisterPath(knownPath, knownPathStr);
    }

    s_copies = std::move(finalCopies);
    s_links = std::move(finalLinks);

    s_mappings.insert(s_copies.begin(), s_copies.end());
    s_mappings.insert(s_links.begin(), s_links.end());

    m_configs.clear();
}

void App::ResourceLinkExtension::OnLoaderResourceRequest(Red::ResourceLoader* aLoader,
                                                         Red::SharedPtr<Red::ResourceToken<>>& aOut,
                                                         Red::ResourcePath aPath, Red::ResourceRequest& aRequest)
{
    {
        std::shared_lock _(s_linksLock);
        const auto& link = s_links.find(aRequest.path);
        if (link != s_links.end())
        {
            aPath = aRequest.path = link->second;
        }
    }

    return Raw::ResourceLoader::SchedulingLoadingJobs(aLoader, aOut, aPath, aRequest);
}

void* App::ResourceLinkExtension::OnDepotResourceRequest(Red::ResourceDepot* aDepot, Red::IAsyncSourcePtr& aOut,
                                                         Red::ResourcePath aPath, Red::RawDiskPosition& aArchive)
{
    {
        std::shared_lock _(s_copiesLock);
        const auto& link = s_copies.find(aPath);
        if (link != s_copies.end())
        {
            aPath = link->second;
        }
    }

    return Raw::ResourceDepot::RequestResource(aDepot, aOut, aPath, aArchive);
}

bool App::ResourceLinkExtension::OnDepotResourceCheck(Red::ResourceDepot* aDepot, Red::ResourcePath aPath)
{
    {
        std::shared_lock _(s_mappingsLock);
        const auto& link = s_mappings.find(aPath);
        if (link != s_mappings.end())
        {
            aPath = link->second;
        }
    }

    return Raw::ResourceDepot::CheckResource(aDepot, aPath);
}

Core::Set<Red::ResourcePath> App::ResourceLinkExtension::GetAliases(Red::ResourcePath aPath)
{
    Core::Set<Red::ResourcePath> result;

    {
        std::shared_lock _(s_mappingsLock);
        for (const auto& [from, to] : s_mappings)
        {
            if (from == aPath)
            {
                result.insert(to);
            }
            else if (to == aPath)
            {
                result.insert(from);
            }
        }
    }

    return result;
}

void App::ResourceLinkExtension::RegisterLink(Red::ResourcePath aLink, Red::ResourcePath aTarget)
{
    std::scoped_lock _(s_linksLock, s_mappingsLock);
    s_links[aLink] = aTarget;
    s_mappings[aLink] = aTarget;
}
