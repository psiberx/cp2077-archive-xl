#pragma once

#include "Red/Shared/LightMutex.hpp"

namespace Red
{
struct TPPAdditionalObjectInfo
{
    TweakDBID itemID;                  // 00
    WeakHandle<ItemObject> itemObject; // 08
};
RED4EXT_ASSERT_SIZE(TPPAdditionalObjectInfo, 0x18);
RED4EXT_ASSERT_OFFSET(TPPAdditionalObjectInfo, itemID, 0x0);
RED4EXT_ASSERT_OFFSET(TPPAdditionalObjectInfo, itemObject, 0x08);
}

namespace Raw::TPPRepresentationComponent
{
using Mutex = Core::OffsetPtr<0x120, Red::LightMutex>;
using AdditionalObjects = Core::OffsetPtr<0x128, Red::DynArray<Red::TPPAdditionalObjectInfo>>;
using TransactionSystem = Core::OffsetPtr<0x138, Red::gameITransactionSystem*>;
using SlotListener = Core::OffsetPtr<0x158, Red::Handle<Red::gameIAttachmentSlotsListener>>;

constexpr auto OnAttach = Core::RawFunc<
    /* addr = */ Red::AddressLib::TPPRepresentationComponent_OnAttach,
    /* type = */ void (*)(Red::gameTPPRepresentationComponent* aComponent, uintptr_t a2)>();

constexpr auto OnItemEquipped = Core::RawFunc<
    /* addr = */ Red::AddressLib::TPPRepresentationComponent_OnItemEquipped,
    /* type = */ void (*)(Red::gameTPPRepresentationComponent* aComponent,
                          Red::TweakDBID aItemID,
                          Red::TweakDBID aSlotID)>();

constexpr auto OnItemUnequipped = Core::RawFunc<
    /* addr = */ Red::AddressLib::TPPRepresentationComponent_OnItemUnequipped,
    /* type = */ void (*)(Red::gameTPPRepresentationComponent* aComponent,
                          Red::TweakDBID aItemID,
                          Red::TweakDBID aSlotID)>();
}
