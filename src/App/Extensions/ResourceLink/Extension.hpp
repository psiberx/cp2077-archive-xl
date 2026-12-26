#pragma once

#include "App/Extensions/ExtensionBase.hpp"
#include "App/Extensions/ResourceLink/Config.hpp"
#include "Red/Shared/ResourceDepot.hpp"

namespace App
{
class ResourceLinkExtension : public ConfigurableExtensionImpl<ResourceLinkConfig>
{
public:
    std::string_view GetName() override;
    bool Load() override;
    bool Unload() override;
    void Configure() override;

    static Core::Set<Red::ResourcePath> GetAliases(Red::ResourcePath aPath);
    static void RegisterLink(Red::ResourcePath aPath, Red::ResourcePath aLink);

private:
    static void OnLoaderResourceRequest(Red::ResourceLoader* aLoader, Red::SharedPtr<Red::ResourceToken<>>& aOut,
                                        Red::ResourcePath aPath, Red::ResourceRequest& aRequest);
    static void* OnDepotResourceRequest(Red::ResourceDepot* aDepot, Red::IAsyncSourcePtr& aOut, Red::ResourcePath aPath,
                                        Red::RawDiskPosition& aArchive);
    static bool OnDepotResourceCheck(Red::ResourceDepot* aDepot, Red::ResourcePath aPath);

    inline static Core::Map<Red::ResourcePath, Red::ResourcePath> s_mappings;
    inline static Red::SharedSpinLock s_mappingsLock;
    inline static Core::Map<Red::ResourcePath, Red::ResourcePath> s_copies;
    inline static Red::SharedSpinLock s_copiesLock;
    inline static Core::Map<Red::ResourcePath, Red::ResourcePath> s_links;
    inline static Red::SharedSpinLock s_linksLock;
};
}
