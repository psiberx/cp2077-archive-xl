#pragma once

#include "Red/Shared/FileSystem.hpp"

namespace Raw::ResourceDepot
{
constexpr auto InitializeArchives = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceDepot_InitializeArchives,
    /* type = */ void (*)(Red::ResourceDepot* aDepot)>{};

constexpr auto LoadArchives = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceDepot_LoadArchives,
    /* type = */ void (*)(Red::ResourceDepot* aDepot, Red::ArchiveGroup& aGroup,
                          const Red::DynArray<Red::CString>& aArchivePaths,
                          Red::DynArray<Red::ResourcePath>& aLoadedResourcePaths,
                          int32_t aMode,
                          uint8_t aFailSeverity)>{};

constexpr auto RequestResource = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceDepot_RequestResource,
    /* type = */ void* (*)(Red::ResourceDepot* aDepot,
                           Red::IAsyncSourcePtr& aOut,
                           Red::ResourcePath aPath,
                           Red::RawDiskPosition& aArchive)>{};

constexpr auto CheckResource = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceDepot_CheckResource,
    /* type = */ bool (*)(Red::ResourceDepot* aDepot, Red::ResourcePath aPath)>{};
}

namespace Raw::ResourceReference
{
constexpr auto EnsureLoaded = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceReference_EnsureLoaded,
    /* type = */ void (*)(Red::ResourceReference<>* aReference)>{};
}
