#pragma once

namespace Raw::StreamingSector
{
constexpr auto Destruct = Core::RawFunc<
    /* addr = */ Red::AddressLib::StreamingSector_dtor,
    /* type = */ void (*)(Red::worldStreamingSector* aSector, uint8_t a2)>();

constexpr auto PostLoad = Core::RawFunc<
    /* addr = */ Red::AddressLib::StreamingSector_PostLoad,
    /* type = */ void (*)(Red::worldStreamingSector* aSector, uint64_t a2)>();
}
