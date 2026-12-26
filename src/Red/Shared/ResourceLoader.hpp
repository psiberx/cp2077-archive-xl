#pragma once

namespace Raw::ResourceLoader
{
constexpr auto LoadAsync = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceLoader_RequestResource,
    /* type = */ void (*)(Red::ResourceLoader* aLoader,
                          Red::SharedPtr<Red::ResourceToken<>>& aToken,
                          Red::ResourceRequest& aRequest)>();

constexpr auto SchedulingLoadingJobs = Core::RawFunc<
    /* addr = */ Red::AddressLib::ResourceLoader_SchedulingLoadingJobs,
    /* type = */ void (*)(Red::ResourceLoader* aLoader,
                          Red::SharedPtr<Red::ResourceToken<>>& aToken,
                          Red::ResourcePath aPath,
                          Red::ResourceRequest& aRequest)>();
}
