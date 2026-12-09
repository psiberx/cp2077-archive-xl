#pragma once

namespace Raw::TransactionSystem
{
constexpr auto IsSlotSpawningAnyItem = Core::RawFunc<
    /* addr = */ Red::AddressLib::TransactionSystem_IsSlotSpawningAnyItem,
    /* type = */ bool (*)(Red::ITransactionSystem*, Red::IScriptable* aOwner, Red::TweakDBID aSlotID)>();
}
