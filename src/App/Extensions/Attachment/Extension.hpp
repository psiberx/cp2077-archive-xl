#pragma once

#include "App/Extensions/ExtensionBase.hpp"
#include "Red/AppearanceChanger.hpp"
#include "Red/Shared/CharacterCustomization.hpp"

namespace App
{
class AttachmentExtension : public Extension
{
public:
    bool Load() override;
    bool Unload() override;
    std::string_view GetName() override;

    static Core::Set<Red::TweakDBID> GetExtraSlots(Red::TweakDBID aBaseSlotID);
    static Core::Set<Red::TweakDBID> GetRelatedSlots(Red::TweakDBID aBaseSlotID);
    static Core::Set<Red::TweakDBID> GetDependentSlots(Red::TweakDBID aBaseSlotID);

private:
    static void OnInitializeSlots(Red::gameAttachmentSlots* aComponent, Red::DynArray<Red::TweakDBID>& aSlotIDs);
    static bool OnSlotSpawningCheck(Red::ITransactionSystem* aSystem, Red::IScriptable* aOwner, Red::TweakDBID aSlotID);
    static void OnAttachTPP(Red::gameTPPRepresentationComponent* aComponent, uintptr_t);
    static void OnItemEquippedTPP(Red::gameTPPRepresentationComponent* aComponent, Red::TweakDBID aItemID,
                                  Red::TweakDBID aSlotID);
    static void OnItemUnequippedTPP(Red::gameTPPRepresentationComponent* aComponent, Red::TweakDBID aItemID,
                                    Red::TweakDBID aSlotID);
    static void OnCheckHairState(Red::gameuiCharacterCustomizationHairstyleController* aComponent,
                                 Red::CharacterBodyPartState& aHairState);
    static void OnFeetSlotUpdated(Red::gameuiCharacterCustomizationFeetController* aComponent);
    static bool OnGetSuffixValue(Raw::AppearanceChanger::GetSuffixValuePtr aOriginalFunc, const Red::ItemID& aItemID,
                                 uint64_t a2, const Red::Handle<Red::GameObject>& aOwner,
                                 const Red::TweakDBID& aSuffixRecordID, Red::CString& aResult);

    static bool IsVisualTagActive(const Red::Handle<Red::Entity>& aOwner, Red::TweakDBID aBaseSlotID,
                                  Red::CName aVisualTag, Red::TweakDBID aEquippedItemID = {});
    static bool IsVisualTagActive(Red::ITransactionSystem* aTransactionSystem, const Red::Handle<Red::Entity>& aOwner,
                                  Red::TweakDBID aSlotID, Red::CName aVisualTag, Red::TweakDBID aEquippedItemID);

    static bool IsAffectedBaseSlotTPP(Red::TweakDBID aSlotID);
    static bool IsAffectedExtraSlotTPP(Red::TweakDBID aSlotID);
    static void RegisterAdditionalObjectToDissolve(Red::gameTPPRepresentationComponent* aComponent,
                                                   Red::TweakDBID aItemID,
                                                   const Red::Handle<Red::ItemObject>& aItemObject);
    static void UnregisterAdditionalObjectToDissolve(Red::gameTPPRepresentationComponent* aComponent,
                                                     Red::TweakDBID aItemID);

    static inline thread_local bool s_skipVisualTagCheck = false;
    static inline Core::Map<Red::TweakDBID, Core::Set<Red::TweakDBID>> s_dependentSlots;
    static inline Core::Map<Red::TweakDBID, Core::Set<Red::TweakDBID>> s_extraSlots;
    static inline Core::Map<Red::TweakDBID, Red::TweakDBID> s_baseSlots;
    static inline Red::SharedSpinLock s_slotsLock;
};
}
