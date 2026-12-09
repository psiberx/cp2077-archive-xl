#pragma once

namespace Raw::AttachmentSlots
{
constexpr auto InitializeSlots = Core::RawFunc<
    /* addr = */ Red::AddressLib::AttachmentSlots_InitializeSlots,
    /* type = */ void (*)(Red::game::AttachmentSlots*, Red::DynArray<Red::TweakDBID>&)>();
}
