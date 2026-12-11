#pragma once

#include "Red/Shared/Entity.hpp"

namespace Red
{
using EntityTemplate = ent::EntityTemplate;
using TemplateAppearance = ent::TemplateAppearance;
using AppearanceDefinition = appearance::AppearanceDefinition;
using AppearancePartOverrides = appearance::AppearancePartOverrides;

struct GarmentAssembler {};

struct GarmentAssemblerState
{
    uintptr_t unk00; // 00
    uintptr_t unk08; // 08
    uintptr_t unk10; // 10
};
RED4EXT_ASSERT_SIZE(GarmentAssemblerState, 0x18);

struct GarmentProcessingContext
{
    SharedPtr<void> unk00;                               // 00
    DynArray<Handle<ent::IComponent>> components;        // 10
    DynArray<Handle<CMesh>> meshes;                      // 20
    DynArray<Handle<ent::EntityTemplate>> templates;     // 30
    DynArray<ResourcePath> resources;                    // 40
    uint64_t unk50;                                      // 50
    Handle<appearance::AppearanceDefinition> definition; // 58
    EntityInitializeRequest request;                     // 68
    JobHandle job;                                       // 138
    int32_t unk140;                                      // 140
};

struct GarmentLoadingParams
{
    Handle<Entity> entity; // 00
};

struct GarmentExtractionParams
{
    Handle<entEntityTemplate> partTemplate;      // 00
    SharedPtr<GarmentProcessingContext> context; // 10
};
}

namespace Raw::GarmentAssembler
{
constexpr auto FindState = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_FindState,
    /* type = */ void* (*)(uintptr_t, Red::GarmentAssemblerState* aOut, Red::WeakHandle<Red::ent::Entity>&)>();

constexpr auto ProcessGarment = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_ProcessGarment,
    /* type = */ void* (*)(Red::SharedPtr<Red::GarmentProcessingContext> & aProcessor, Red::JobQueue& aJobQueue,
                           const Red::Handle<Red::AppearanceDefinition>& aAppearance, void* a4,
                           Red::GarmentLoadingParams* aParams)>();

constexpr auto ExtractComponentsJob = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_ExtractComponentsJob,
    /* type = */ void (*)(Red::SharedPtr<Red::GarmentProcessingContext>& aContext,
                          Red::Handle<Red::entEntityTemplate>& aPartTemplate, void* a3,
                          const Red::JobGroup& aJobGroup)>();

using ProcessMesh = void (*)(Red::GarmentProcessingContext* aProcessor,
                             uint32_t aIndex,
                             const Red::Handle<Red::EntityTemplate>& aPartTemplate,
                             const Red::SharedPtr<Red::ResourceToken<>>& aMeshToken,
                             const Red::Handle<Red::IComponent>& aComponent,
                             const Red::JobGroup& aJobGroup);

constexpr auto ProcessSkinnedMesh = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_ProcessSkinnedMesh,
    /* type = */ ProcessMesh>();

constexpr auto ProcessMorphedMesh = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_ProcessMorphedMesh,
    /* type = */ ProcessMesh>();

constexpr auto OnGameDetach = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssembler_OnGameDetach,
    /* type = */ void (*)(uintptr_t)>();
}

namespace Raw::GarmentAssemblerState
{
constexpr auto AddParts = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssemblerState_AddParts,
    /* type = */ bool (*)(Red::GarmentAssemblerState* aState, const Red::Handle<Red::AppearanceDefinition>& aApperance,
                          uint64_t aItemHash, int32_t aOffset, int32_t aRequestID)>();

constexpr auto AddPartsOverride = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssemblerState_AddPartsOverride,
    /* type = */ bool (*)(Red::GarmentAssemblerState* aState, const Red::Handle<Red::AppearanceDefinition>& aApperance,
                          uint64_t aItemHash, int32_t aRequestID)>();

constexpr auto AddPartsCustomOverride = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssemblerState_AddPartsCustomOverride,
    /* type = */ bool (*)(Red::GarmentAssemblerState* aState,
                          const Red::DynArray<Red::AppearancePartOverrides>& aOverrides, uint64_t aItemHash,
                          int32_t aRequestID)>();

constexpr auto RemoveParts = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssemblerState_RemoveParts,
    /* type = */ bool (*)(Red::GarmentAssemblerState* aState, uint64_t aItemHash, int32_t aRequestID)>();

constexpr auto RemovePartsOverride = Core::RawFunc<
    /* addr = */ Red::AddressLib::GarmentAssemblerState_RemovePartsOverride,
    /* type = */ bool (*)(Red::GarmentAssemblerState* aState, uint64_t aItemHash, int32_t aRequestID)>();
}
