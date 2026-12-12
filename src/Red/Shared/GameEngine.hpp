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

constexpr auto LoadScripts = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_LoadScripts,
    /* type = */ bool (*)(Red::CBaseEngine& aEngine, Red::CString& aPath, uint64_t aTimestamp, void* a4, bool a5)>();

constexpr auto InvokeSCC = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_InvokeSCC,
    /* type = */ bool (*)(Red::CString& aSourceDir, Red::CString& aBlobPath, uint8_t aProfile,
                          int64_t a4, int32_t a5, int32_t a6, Red::CString* aOutput)>();

constexpr auto Shutdown = Core::RawFunc<
    /* addr = */ Red::AddressLib::CBaseEngine_Shutdown,
    /* type = */ void (*)(Red::CBaseEngine* aEngine)>();
}
