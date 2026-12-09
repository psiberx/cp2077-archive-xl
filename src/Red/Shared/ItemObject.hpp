#pragma once

namespace Raw::ItemObject
{
using ItemID = Core::OffsetPtr<0x288, Red::ItemID>;

constexpr auto MatchVisualTag = Core::RawVFunc<
    /* offset = */ 0x280,
    /* type = */ bool (Red::ItemObject::*)(Red::CName aTags)>();

constexpr auto GetAppearanceName = Core::RawVFunc<
    /* offset = */ 0x288,
    /* type = */ Red::CName* (Red::ItemObject::*)(Red::CName& aOut)>();
}
