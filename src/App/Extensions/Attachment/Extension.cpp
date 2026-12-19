#include "Extension.hpp"
#include "App/Extensions/Garment/Extension.hpp"
#include "Red/Shared/AttachmentSlots.hpp"
#include "Red/Shared/ItemObject.hpp"
#include "Red/Shared/TransactionSystem.hpp"
#include "Red/TPPRepresentationComponent.hpp"
#include "Red/Shared/TweakDB.hpp"

namespace
{
constexpr auto ExtensionName = "EntityAttachment";

constexpr auto HeadSlot = Red::TweakDBID("AttachmentSlots.Head");
constexpr auto FaceSlot = Red::TweakDBID("AttachmentSlots.Eyes");
constexpr auto TorsoSlot = Red::TweakDBID("AttachmentSlots.Torso");
constexpr auto ChestSlot = Red::TweakDBID("AttachmentSlots.Chest");
constexpr auto LegsSlot = Red::TweakDBID("AttachmentSlots.Legs");
constexpr auto FeetSlot = Red::TweakDBID("AttachmentSlots.Feet");
constexpr auto HandsSlot = Red::TweakDBID("AttachmentSlots.Hands");
constexpr auto TPPAffectedSlots = {HeadSlot, FaceSlot};

constexpr auto InnerSleevesSuffix = Red::TweakDBID("itemsFactoryAppearanceSuffix.Partial");
constexpr auto HideInnerSleevesTag = Red::CName("hide_T1part");
constexpr auto HideInnerSleevesSuffixValue = "Part";
constexpr auto ShowInnerSleevesSuffixValue = "Full";

constexpr auto EmptyAppearanceName = Red::CName("empty_appearance_default");
constexpr auto HideFootwearTag = Red::CName("hide_S1");
}

std::string_view App::AttachmentExtension::GetName()
{
    return ExtensionName;
}

bool App::AttachmentExtension::Load()
{
    HookAfter<Raw::AttachmentSlots::InitializeSlots>(&OnInitializeSlots).OrThrow();
    Hook<Raw::TransactionSystem::IsSlotSpawningAnyItem>(&OnSlotSpawningCheck).OrThrow();
    HookAfter<Raw::TPPRepresentationComponent::OnAttach>(&OnAttachTPP).OrThrow();
    HookBefore<Raw::TPPRepresentationComponent::OnItemEquipped>(&OnItemEquippedTPP).OrThrow();
    HookBefore<Raw::TPPRepresentationComponent::OnItemUnequipped>(&OnItemUnequippedTPP).OrThrow();
    HookAfter<Raw::CharacterCustomizationHairstyleController::CheckState>(&OnCheckHairState).OrThrow();
    HookAfter<Raw::CharacterCustomizationFeetController::OnSlotUpdated>(&OnFeetSlotUpdated).OrThrow();
    HookWrap<Raw::AppearanceChanger::GetSuffixValue>(&OnGetSuffixValue).OrThrow();

    {
        std::unique_lock _(s_slotsLock);
        s_dependentSlots[TorsoSlot].insert(ChestSlot);
        s_dependentSlots[FeetSlot].insert(LegsSlot);
        s_dependentSlots[HandsSlot].insert(ChestSlot);
        s_dependentSlots[HandsSlot].insert(TorsoSlot);
    }

    return true;
}

bool App::AttachmentExtension::Unload()
{
    Unhook<Raw::AttachmentSlots::InitializeSlots>();
    Unhook<Raw::TransactionSystem::IsSlotSpawningAnyItem>();
    Unhook<Raw::TPPRepresentationComponent::OnAttach>();
    Unhook<Raw::TPPRepresentationComponent::OnItemEquipped>();
    Unhook<Raw::TPPRepresentationComponent::OnItemUnequipped>();
    Unhook<Raw::CharacterCustomizationHairstyleController::CheckState>();
    Unhook<Raw::CharacterCustomizationFeetController::OnSlotUpdated>();
    Unhook<Raw::AppearanceChanger::GetSuffixValue>();

    return true;
}

void App::AttachmentExtension::OnInitializeSlots(Red::game::AttachmentSlots* aComponent,
                                                 Red::DynArray<Red::TweakDBID>& aSlotIDs)
{
    if (!aSlotIDs.IsEmpty())
    {
// #ifndef NDEBUG
//         const auto entity = Raw::IComponent::Owner::Ptr(aComponent);
//         const auto entityID = Raw::Entity::EntityID::Ptr(entity);
//         LogDebug("[{}] [event=InitializeSlots ent={}]", ExtensionName, entityID->hash);
// #endif

        std::unique_lock _(s_slotsLock);

        for (auto& slotID : aSlotIDs)
        {
            auto parentSlotID = Red::GetFlatValue<Red::TweakDBID>({slotID, ".parentSlot"});
            if (parentSlotID)
            {
#ifndef NDEBUG
                auto debugSlotName = Red::ToStringDebug(slotID);
                auto debugParentName = Red::ToStringDebug(parentSlotID);
#endif
                s_extraSlots[parentSlotID].insert(slotID);
                s_baseSlots[slotID] = parentSlotID;
            }

            auto dependencySlotIDs = Red::GetFlatPtr<Red::DynArray<Red::TweakDBID>>({slotID, ".dependencySlots"});
            if (dependencySlotIDs)
            {
                for (const auto dependencySlotID : *dependencySlotIDs)
                {
#ifndef NDEBUG
                    auto debugSlotName = Red::ToStringDebug(slotID);
                    auto debugDependencyName = Red::ToStringDebug(dependencySlotID);
#endif
                    s_dependentSlots[dependencySlotID].insert(slotID);
                }
            }
        }
    }
}

bool App::AttachmentExtension::OnSlotSpawningCheck(Red::ITransactionSystem* aSystem, Red::IScriptable* aOwner,
                                                   Red::TweakDBID aSlotID)
{
#ifndef NDEBUG
    auto debugSlotName = Red::ToStringDebug(aSlotID);
#endif

    bool result = Raw::TransactionSystem::IsSlotSpawningAnyItem(aSystem, aOwner, aSlotID);

    if (!result)
    {
        std::shared_lock _(s_slotsLock);
        const auto& subSlots = s_extraSlots.find(aSlotID);
        if (subSlots != s_extraSlots.end())
        {
            for (const auto& subSlotID : subSlots->second)
            {
                if (!aSystem->IsSlotEmpty(aOwner, subSlotID) ||
                    Raw::TransactionSystem::IsSlotSpawningAnyItem(aSystem, aOwner, subSlotID))
                {
                    result = true;
                    break;
                }
            }
        }
    }

    return result;
}

void App::AttachmentExtension::OnAttachTPP(Red::game::TPPRepresentationComponent* aComponent, uintptr_t)
{
#ifndef NDEBUG
    LogDebug("[{}] [event=AttachTPP]", ExtensionName);
#endif

    auto transactionSystem = Red::GetGameSystem<Red::ITransactionSystem>();

    std::shared_lock _(s_slotsLock);

    for (const auto slotID : TPPAffectedSlots)
    {
        const auto& subSlots = s_extraSlots.find(slotID);
        if (subSlots != s_extraSlots.end())
        {
            for (const auto& subSlotID : subSlots->second)
            {
                if (!aComponent->affectedAppearanceSlots.Contains(subSlotID))
                {
                    aComponent->affectedAppearanceSlots.PushBack(subSlotID);
                }

                if (aComponent->owner)
                {
#ifndef NDEBUG
                    auto debugSlotName = Red::ToStringDebug(subSlotID);
#endif

                    auto slotData = transactionSystem->FindSlotData(aComponent->owner,
                                                                   [subSlotID](const Red::AttachmentSlotData& aSlotData)
                                                                   {
                                                                       return aSlotData.slotID == subSlotID;
                                                                   });
                    if (slotData && slotData->itemObject)
                    {
                        const auto& itemID = Raw::ItemObject::ItemID::Ref(slotData->itemObject).tdbid;
#ifndef NDEBUG
                        auto debugItemName = Red::ToStringDebug(itemID);
#endif
                        RegisterAdditionalObjectToDissolve(aComponent, itemID, slotData->itemObject);
                    }
                }
            }
        }
    }
}

void App::AttachmentExtension::OnItemEquippedTPP(Red::game::TPPRepresentationComponent* aComponent,
                                                 Red::TweakDBID aItemID, Red::TweakDBID aSlotID)
{
    if (!IsAffectedBaseSlotTPP(aSlotID) && IsAffectedExtraSlotTPP(aSlotID))
    {
        auto transactionSystem = Raw::TPPRepresentationComponent::TransactionSystem::Ref(aComponent);

        Red::Handle<Red::ItemObject> itemObject;
        transactionSystem->GetItemInSlot(aComponent->owner, aSlotID, itemObject);

        if (itemObject)
        {
            RegisterAdditionalObjectToDissolve(aComponent, aItemID, itemObject);
        }
    }
}

void App::AttachmentExtension::OnItemUnequippedTPP(Red::game::TPPRepresentationComponent* aComponent,
                                                   Red::TweakDBID aItemID, Red::TweakDBID aSlotID)
{

    UnregisterAdditionalObjectToDissolve(aComponent, aItemID);
}

bool App::AttachmentExtension::IsAffectedBaseSlotTPP(Red::TweakDBID aSlotID)
{
    return std::ranges::find(TPPAffectedSlots, aSlotID) != TPPAffectedSlots.end();
}

bool App::AttachmentExtension::IsAffectedExtraSlotTPP(Red::TweakDBID aSlotID)
{
#ifndef NDEBUG
    auto debugSlotName = Red::ToStringDebug(aSlotID);
#endif

    Red::TweakDBID baseSlotID;

    {
        std::shared_lock _(s_slotsLock);
        const auto baseSlotIt = s_baseSlots.find(aSlotID);

        if (baseSlotIt == s_baseSlots.end())
        {
            return false;
        }

        baseSlotID = baseSlotIt.value();
    }

    return IsAffectedBaseSlotTPP(baseSlotID);
}

void App::AttachmentExtension::RegisterAdditionalObjectToDissolve(Red::gameTPPRepresentationComponent* aComponent,
                                                                  Red::TweakDBID aItemID,
                                                                  const Red::Handle<Red::ItemObject>& aItemObject)
{
    std::scoped_lock _(Raw::TPPRepresentationComponent::Mutex::Ref(aComponent));
    auto& additionalObjects = Raw::TPPRepresentationComponent::AdditionalObjects::Ref(aComponent);

    additionalObjects.EmplaceBack(aItemID, aItemObject);
}

void App::AttachmentExtension::UnregisterAdditionalObjectToDissolve(Red::gameTPPRepresentationComponent* aComponent,
                                                                    Red::TweakDBID aItemID)
{
    std::scoped_lock _(Raw::TPPRepresentationComponent::Mutex::Ref(aComponent));
    auto& additionalObjects = Raw::TPPRepresentationComponent::AdditionalObjects::Ref(aComponent);

    auto it = std::ranges::find_if(additionalObjects, [&](auto& aObject) { return aObject.itemID == aItemID; });
    if (it != additionalObjects.end())
    {
        additionalObjects.Erase(it);
    }
}

void App::AttachmentExtension::OnCheckHairState(Red::game::ui::CharacterCustomizationHairstyleController* aComponent,
                                                Red::CharacterBodyPartState& aHairState)
{
    if (aHairState == Red::CharacterBodyPartState::Hidden)
    {
        auto owner = Red::ToHandle(aComponent->owner);
        if (IsVisualTagActive(owner, HeadSlot, GarmentExtension::ForceHairTag))
        {
            aHairState = Red::CharacterBodyPartState::Visible;
        }
    }
}

void App::AttachmentExtension::OnFeetSlotUpdated(Red::game::ui::CharacterCustomizationFeetController* aComponent)
{
    auto transactionSystem = Red::GetGameSystem<Red::ITransactionSystem>();
    auto activeFeetSlot = transactionSystem->FindAttachedItemsIf(aComponent->owner, [](auto& aSlotData) {
        if (!aSlotData.itemObject)
        {
            return false;
        }

        Red::CName itemAppearance;
        Raw::ItemObject::GetAppearanceName(aSlotData.itemObject, itemAppearance);

        if (itemAppearance == EmptyAppearanceName)
        {
            return false;
        }

        return aSlotData.slotID == FeetSlot || Raw::ItemObject::MatchVisualTag(aSlotData.itemObject, HideFootwearTag);
    });

    auto liftedState = activeFeetSlot ? Red::CharacterBodyPartState::Visible : Red::CharacterBodyPartState::Hidden;
    auto flatState = activeFeetSlot ? Red::CharacterBodyPartState::Hidden : Red::CharacterBodyPartState::Visible;

    if (liftedState != Red::CharacterBodyPartState::Visible)
    {
        if (transactionSystem->IsSlotEmptySpawningItem(aComponent->owner, FeetSlot))
        {
            liftedState = Red::CharacterBodyPartState::Visible;
            flatState = Red::CharacterBodyPartState::Hidden;
        }
    }

    if (liftedState == Red::CharacterBodyPartState::Visible)
    {
        auto owner = Red::ToHandle(aComponent->owner);
        if (IsVisualTagActive(owner, FeetSlot, GarmentExtension::ForceFlatFeetTag))
        {
            liftedState = Red::CharacterBodyPartState::Hidden;
            flatState = Red::CharacterBodyPartState::Visible;
        }
    }

    auto* liftedFeetData = Raw::CharacterCustomizationFeetController::LiftedFeetData::Ptr(aComponent);
    auto* flatFeetData = Raw::CharacterCustomizationFeetController::FlatFeetData::Ptr(aComponent);

    Raw::CharacterCustomizationBodyPartsController::UpdateAppearances(aComponent, liftedState, liftedFeetData,
                                                                      aComponent->liftedFeetGroupName, aComponent->ref);
    Raw::CharacterCustomizationBodyPartsController::UpdateAppearances(aComponent, flatState, flatFeetData,
                                                                      aComponent->flatFeetGroupName, aComponent->ref);
}

bool App::AttachmentExtension::OnGetSuffixValue(Raw::AppearanceChanger::GetSuffixValuePtr aOriginalFunc,
                                                const Red::ItemID& aItemID, uint64_t a2,
                                                const Red::Handle<Red::GameObject>& aOwner,
                                                const Red::TweakDBID& aSuffixRecordID,
                                                Red::CString& aResult)
{
    if (aOwner && a2 && aSuffixRecordID == InnerSleevesSuffix && !s_skipVisualTagCheck)
    {
        aResult = IsVisualTagActive(aOwner, TorsoSlot, HideInnerSleevesTag, aItemID.tdbid)
                      ? HideInnerSleevesSuffixValue
                      : ShowInnerSleevesSuffixValue;
        return true;
    }

    return aOriginalFunc(aItemID, a2, aOwner, aSuffixRecordID, aResult);
}

bool App::AttachmentExtension::IsVisualTagActive(const Red::Handle<Red::Entity>& aOwner,
                                                 Red::TweakDBID aBaseSlotID, Red::CName aVisualTag,
                                                 Red::TweakDBID aEquippedItemID)
{
    auto transactionSystem = Red::GetGameSystem<Red::ITransactionSystem>();

    if (IsVisualTagActive(transactionSystem, aOwner, aBaseSlotID, aVisualTag, aEquippedItemID))
    {
        return true;
    }
    else
    {
        std::shared_lock _(s_slotsLock);
        const auto& subSlots = s_extraSlots.find(aBaseSlotID);
        if (subSlots != s_extraSlots.end())
        {
            for (const auto& subSlotID : subSlots->second)
            {
                if (IsVisualTagActive(transactionSystem, aOwner, subSlotID, aVisualTag, aEquippedItemID))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool App::AttachmentExtension::IsVisualTagActive(Red::ITransactionSystem* aTransactionSystem,
                                                 const Red::Handle<Red::Entity>& aOwner,
                                                 Red::TweakDBID aSlotID, Red::CName aVisualTag,
                                                 Red::TweakDBID aEquippedItemID)
{
    auto slotData = aTransactionSystem->FindSlotData(aOwner,
                                                     [aSlotID](const Red::AttachmentSlotData& aSlotData)
                                                     {
                                                         return aSlotData.slotID == aSlotID;
                                                     });
    if (slotData)
    {
#ifndef NDEBUG
        auto debugSlotName = Red::ToStringDebug(aSlotID);
#endif

        if (slotData->itemObject)
        {
            Red::CName itemAppearance;
            Raw::ItemObject::GetAppearanceName(slotData->itemObject, itemAppearance);

            return itemAppearance && itemAppearance != EmptyAppearanceName &&
                   aTransactionSystem->MatchVisualTag(slotData->itemObject, aVisualTag, false);
        }

//         if (slotData->spawningItemID && slotData->spawningItemID.tdbid != aEquippedItemID)
//         {
// #ifndef NDEBUG
//             auto debugItemName = Red::ToStringDebug(slotData->spawningItemID.tdbid);
//             auto debugEquipppedItemName = Red::ToStringDebug(aEquippedItemID);
// #endif
//
//             return aTransactionSystem->MatchVisualTagByItemID(slotData->spawningItemID, aOwner, aVisualTag);
//         }

//         if (slotData->appearanceItemID)
//         {
// #ifndef NDEBUG
//             auto debugItemName = Red::ToStringDebug(slotData->appearanceItemID.tdbid);
// #endif
//
//             return aTransactionSystem->MatchVisualTagByItemID(slotData->appearanceItemID, aOwner, aVisualTag);
//         }
    }

    return false;
}

Core::Set<Red::TweakDBID> App::AttachmentExtension::GetExtraSlots(Red::TweakDBID aBaseSlotID)
{
    std::shared_lock _(s_slotsLock);
    const auto& extraSlotsIt = s_extraSlots.find(aBaseSlotID);

    if (extraSlotsIt == s_extraSlots.end())
        return {};

    return extraSlotsIt.value();
}

Core::Set<Red::TweakDBID> App::AttachmentExtension::GetRelatedSlots(Red::TweakDBID aBaseSlotID)
{
    Core::Set<Red::TweakDBID> result;
    result.insert(aBaseSlotID);

    {
        std::shared_lock _(s_slotsLock);
        const auto& extraSlotsIt = s_extraSlots.find(aBaseSlotID);
        if (extraSlotsIt != s_extraSlots.end())
        {
            const auto& subSlots = extraSlotsIt.value();
            result.insert(subSlots.begin(), subSlots.end());
        }
    }

    return result;
}

Core::Set<Red::TweakDBID> App::AttachmentExtension::GetDependentSlots(Red::TweakDBID aBaseSlotID)
{
    std::shared_lock _(s_slotsLock);
    const auto& dependentSlotsIt = s_dependentSlots.find(aBaseSlotID);

    if (dependentSlotsIt == s_dependentSlots.end())
        return {};

    return dependentSlotsIt.value();
}
