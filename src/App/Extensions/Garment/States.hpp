#pragma once

#include "App/Extensions/Garment/Dynamic.hpp"
#include "App/Extensions/Garment/Prefix.hpp"
#include "App/Extensions/Garment/Tags.hpp"
#include "App/Extensions/Garment/Wrapper.hpp"
#include "Red/AppearanceResource.hpp"
#include "Red/GarmentAssembler.hpp"

namespace App
{
class ComponentState
{
public:
    ComponentState(Red::CName aName) noexcept;
    ComponentState(const ComponentState&) = delete;
    ComponentState(ComponentState&&) noexcept = default;

    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] bool IsOverridden() const;

    void AddHidingChunkMaskOverride(uint64_t aHash, uint64_t aChunkMask);
    void AddShowingChunkMaskOverride(uint64_t aHash, uint64_t aChunkMask);
    bool RemoveChunkMaskOverride(uint64_t aHash);
    [[nodiscard]] uint64_t GetOverriddenChunkMask(uint64_t aOriginalMask) const;
    [[nodiscard]] uint64_t GetHidingChunkMask() const;
    [[nodiscard]] uint64_t GetShowingChunkMask() const;
    [[nodiscard]] bool HasOverriddenChunkMask() const;
    [[nodiscard]] bool ChangesChunkMask() const;

    void AddAppearanceOverride(uint64_t aHash, Red::CName aAppearance);
    bool RemoveAppearanceOverride(uint64_t aHash);
    [[nodiscard]] Red::CName GetAppearanceOverridde() const;
    [[nodiscard]] bool HasAppearanceOverriddes() const;
    [[nodiscard]] bool ChangesAppearance() const;

    void LinkToPart(Red::ResourcePath aResource);
    [[nodiscard]] bool IsFromAppearancePart() const;
    [[nodiscard]] Red::ResourcePath GetAppearancePart() const;

private:
    std::string m_name;
    Red::ResourcePath m_part;
    Core::Map<uint64_t, uint64_t> m_hidingChunkMasks;
    Core::Map<uint64_t, uint64_t> m_showingChunkMasks;
    Core::Map<uint64_t, Red::CName> m_appearanceNames;
    bool m_chunkMaskChanged;
    bool m_appearanceChanged;
};

class ResourceState
{
public:
    ResourceState(Red::ResourcePath aPath) noexcept;
    ResourceState(const ResourceState&) = delete;
    ResourceState(ResourceState&&) noexcept = default;

    [[nodiscard]] const Red::ResourcePath& GetPath() const;
    [[nodiscard]] bool IsOverridden() const;

    void AddOffsetOverride(uint64_t aHash, int32_t aOffset);
    bool RemoveOffsetOverride(uint64_t aHash);
    [[nodiscard]] int32_t GetOverriddenOffset() const;

    void LinkToAppearance(DynamicAppearanceName aAppearance);
    [[nodiscard]] const DynamicAppearanceName& GetActiveAppearance() const;
    [[nodiscard]] bool IsDynamicPart() const;
    [[nodiscard]] Red::CName GetActiveVariant() const;
    [[nodiscard]] const DynamicPartList& GetActiveVariantParts() const;
    [[nodiscard]] const DynamicTagList& GetActiveVariantOverrides() const;

private:
    Red::ResourcePath m_path;
    DynamicAppearanceName m_appearance;
    Core::Map<uint64_t, int32_t> m_overridenOffsets;
    Core::Map<uint64_t, int32_t> m_lastValidOffsets;
};

class EntityState
{
public:
    EntityState(const Red::Handle<Red::Entity>& aEntity,
                Core::SharedPtr<DynamicAppearanceController> aDynamicAppearance) noexcept;
    EntityState(const EntityState&) = delete;
    EntityState(EntityState&&) = delete;
    ~EntityState();

    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] Red::Handle<Red::Entity> GetEntity() const;
    [[nodiscard]] bool IsValid() const;

    [[nodiscard]] Core::Set<Red::CName> GetPartComponentNames(Red::ResourcePath aResourcePath) const;

    bool ApplyChunkMaskOverride(const Red::Handle<Red::IComponent>& aComponent);
    void AddChunkMaskOverride(uint64_t aHash, Red::CName aComponentName, uint64_t aChunkMask, bool aShow = false);
    void RemoveChunkMaskOverrides(uint64_t aHash);

    bool ApplyAppearanceOverride(const Red::Handle<Red::IComponent>& aComponent);
    void AddAppearanceOverride(uint64_t aHash, Red::CName aComponentName, Red::CName aAppearance);
    void RemoveAppearanceOverrides(uint64_t aHash);

    bool ApplyOffsetOverrides(const Red::DynArray<Red::ResourcePath>& aResources, Red::DynArray<int32_t>& aOffsets) const;
    [[nodiscard]] int32_t GetOffsetOverride(Red::ResourcePath aResourcePath) const;
    void AddOffsetOverride(uint64_t aHash, Red::ResourcePath aResourcePath, int32_t aOffset);
    void RemoveOffsetOverrides(uint64_t aHash);

    bool SelectDynamicAppearance(DynamicAppearanceName& aSelector, Red::EntityTemplate* aResource,
                                  Red::TemplateAppearance*& aAppearance);
    bool SelectDynamicAppearance(DynamicAppearanceName& aSelector, Red::AppearanceResource* aResource,
                                 Red::Handle<Red::AppearanceDefinition>& aDefinition);
    void ToggleConditionalComponents(const Red::DynArray<Red::Handle<Red::IComponent>>& aComponents);
    void ApplyDynamicAppearance(const Red::DynArray<Red::Handle<Red::IComponent>>& aComponents);
    bool ApplyDynamicAppearance(const Red::Handle<Red::IComponent>& aComponent, Red::ResourcePath aResource);
    void LinkComponentToPart(Red::Handle<Red::IComponent>& aComponent, Red::ResourcePath aResource);
    void LinkPartToAppearance(Red::ResourcePath aResource, DynamicAppearanceName& aAppearance);
    void LinkPartToAppearance(Red::ResourcePath aResource, Red::CName aAppearance);
    void UpdateDynamicAttributes();
    void UpdateDynamicAttributes(Red::TweakDBID aEquippedItemID);

    void RemoveAllOverrides(uint64_t aHash);

private:
    struct WeightedAppearanceMatch
    {
        int8_t weight;
        const Red::Handle<Red::AppearanceDefinition>& definition;
    };

    struct WeightedComponentMatch
    {
        int8_t weight;
        const Red::Handle<Red::IComponent>& component;
    };

    struct WeightedComponentGroup
    {
        int8_t maxWeight = 0;
        Core::Vector<WeightedComponentMatch> matches;
    };

    bool ApplyDynamicAppearance(const ComponentWrapper& aComponentWrapper, const DynamicPartList& aVariant,
                                bool aSetAppearance);

    Core::SharedPtr<ComponentState> GetComponentState(Red::CName aComponentName);
    Core::SharedPtr<ComponentState> FindComponentState(Red::CName aComponentName) const;

    Core::SharedPtr<ResourceState> GetResourceState(Red::ResourcePath aResourcePath);
    Core::SharedPtr<ResourceState> FindResourceState(Red::ResourcePath aResourcePath) const;

    Red::ResourcePath GetOriginalResource(const ComponentWrapper& aComponent);
    Red::CName GetOriginalAppearance(const ComponentWrapper& aComponent);
    uint64_t GetOriginalChunkMask(const ComponentWrapper& aComponent);

    std::string m_name;
    Red::WeakHandle<Red::Entity> m_entityWeak;
    mutable Red::SharedSpinLock m_stateLock;
    Core::Map<Red::CName, Core::SharedPtr<ComponentState>> m_componentStates;
    Core::Map<Red::ResourcePath, Core::SharedPtr<ResourceState>> m_resourceStates;
    Core::Map<Red::ResourcePath, Core::Set<Red::CName>> m_partComponents;
    mutable Red::SharedSpinLock m_originalLock;
    Core::Map<uint64_t, Red::ResourcePath> m_originalResources;
    Core::Map<uint64_t, Red::CName> m_originalAppearances;
    Core::Map<uint64_t, uint64_t> m_originalChunkMasks;
    Core::SharedPtr<DynamicAppearanceController> m_dynamicAppearance;
    Core::SharedPtr<ComponentPrefixResolver> m_prefixResolver;
};

using EntityStatePtr = Core::SharedPtr<EntityState>;

class OverrideStateManager
{
public:
    explicit OverrideStateManager(Core::SharedPtr<DynamicAppearanceController> aDynamicAppearance);

    [[nodiscard]] Core::SharedPtr<EntityState> GetFirstEntityState();
    [[nodiscard]] Core::SharedPtr<EntityState> GetEntityState(uint64_t aContext);
    [[nodiscard]] Core::SharedPtr<EntityState> GetEntityState(Red::Entity* aEntity);

    [[nodiscard]] Core::SharedPtr<EntityState> FindEntityState(Red::Entity* aEntity);
    [[nodiscard]] Core::SharedPtr<EntityState> FindEntityState(Red::ResourcePath aPath);
    [[nodiscard]] Core::SharedPtr<EntityState> FindEntityState(Red::GarmentProcessingContext* aProcessor);
    [[nodiscard]] Core::SharedPtr<EntityState> FindEntityState(uintptr_t aPointer);

    void ClearStates();

    void LinkEntityToAssembler(Red::Entity* aEntity, Red::GarmentProcessingContext* aProcessor);
    void LinkEntityToPointer(Red::Entity* aEntity, uintptr_t aPointer);
    void LinkComponentToPart(Red::Handle<Red::IComponent>& aComponent, Red::ResourcePath aResource);
    void UpdateDynamicAttributes();

private:
    Red::SharedSpinLock m_lock;
    Core::Map<Red::Entity*, Core::SharedPtr<EntityState>> m_entityStates;
    Core::Map<Red::ResourcePath, Core::SharedPtr<EntityState>> m_entityStatesByPath;
    Core::Map<Red::GarmentProcessingContext*, Core::SharedPtr<EntityState>> m_entityStatesByProcessor;
    Core::Map<uintptr_t, Core::SharedPtr<EntityState>> m_entityStatesByPointer;
    Core::SharedPtr<DynamicAppearanceController> m_dynamicAppearance;
};
}
