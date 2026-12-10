#pragma once

namespace Raw::CBaseEngine
{
constexpr auto InitEngine = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_InitEngine,
    /* type = */ bool (*)(Red::CBaseEngine* aEngine, Red::CGameOptions& aOptions)>();

constexpr auto LoadGatheredResources = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_LoadGatheredResources,
    /* type = */ bool (*)(Red::CBaseEngine* aEngine)>();

constexpr auto ProcessMainLoopFrame = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_ProcessMainLoopFrame,
    /* type = */ bool (*)(Red::CBaseEngine* aEngine, float aDelta)>();

constexpr auto Shutdown = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_Shutdown,
    /* type = */ void (*)(Red::CBaseEngine* aEngine)>();
}
