#pragma once

#include "Red/Shared/RawInput.hpp"

namespace Red
{
struct InkLayerManager
{
    uint8_t unk00[0x38];               // 00
    DynArray<Handle<inkLayer>> layers; // 38
};
RED4EXT_ASSERT_OFFSET(InkLayerManager, layers, 0x38);

struct InkSystem
{
    static InkSystem* Get();

    InkLayerManager* GetLayerManager();
    DynArray<Handle<inkLayer>>& GetLayers();
    [[nodiscard]] Handle<inkLayer> GetLayer(CName aLayerName) const;

    template<class T>
    requires std::is_base_of_v<inkLayer, T>
    [[nodiscard]] Handle<T> GetLayer() const
    {
        auto layer = GetLayer(T::NAME);

        if (!layer)
            return {};

        return *reinterpret_cast<Handle<T>*>(&layer);
    }

    WeakHandle<inkISystemRequestsHandler>& GetSystemRequestsHandler();
    inkISystemRequestsHandler* GetSystemRequestsHandlerPtr();

    uint8_t unk00[0x2C0];                                  // 000
    Vector2 pointerScreenPosition;                         // 2C0
    Vector2 pointerWindowPosition;                         // 2C8
    uint8_t unk2D0[0x2E8 - 0x2D0];                         // 2FA
    WeakHandle<inkWidget> inputWidget;                     // 2E8
    KeyboardState keyboardState;                           // 2F8
    uint8_t unk2FA[0x328 - 0x2FA];                         // 2FA
    DynArray<Handle<inkWidget>> hoverWidgets;              // 328
    uint8_t unk330[0x370 - 0x338];                         // 330
    WeakHandle<inkISystemRequestsHandler> requestsHandler; // 370
    DynArray<SharedPtr<InkLayerManager>> layerManagers;    // 380
    WeakPtr<InkLayerManager> activeManager;                // 390
    WeakHandle<inkLayer> activeLayer;                      // 3A0
    bool isPreGame;                                        // 3B0
};
RED4EXT_ASSERT_OFFSET(InkSystem, inputWidget, 0x2E8);
RED4EXT_ASSERT_OFFSET(InkSystem, keyboardState, 0x2F8);
RED4EXT_ASSERT_OFFSET(InkSystem, requestsHandler, 0x370);
RED4EXT_ASSERT_OFFSET(InkSystem, layerManagers, 0x380);
}

namespace Raw::inkSystem
{
using EnhancedScriptSupport = Core::RawPtr<Red::AddressLib::InkSystem_EnhancedScriptSupportFlag, bool>;
using ControllerInjection = Core::RawPtr<Red::AddressLib::InkSystem_ControllerInjectionFlag, bool>;

constexpr auto Instance = Core::RawPtr<
    /* addr = */ Red::AddressLib::InkSystem_Instance,
    /* type = */ Red::InkSystem*>();

constexpr auto ProcessInputEvents = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkSystem_ProcessInputEvents,
    /* type = */ void (*)(Red::InkSystem*, uint64_t a2, Red::RawInputBuffer&)>();

constexpr auto ProcessCharacterEvent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkSystem_ProcessCharacterEvent,
    /* type = */ bool (*)(Red::InkSystem*, Red::EInputKey, Red::EInputAction)>();
}

namespace Red
{
inline InkSystem* InkSystem::Get()
{
    return Raw::inkSystem::Instance;
}

inline InkLayerManager* InkSystem::GetLayerManager()
{
    return layerManagers[0].instance;
}

inline DynArray<Handle<inkLayer>>& InkSystem::GetLayers()
{
    return layerManagers[0]->layers;
}

inline Handle<inkLayer> InkSystem::GetLayer(CName aLayerName) const
{
    auto it = std::find_if(layerManagers[0]->layers.Begin(), layerManagers[0]->layers.End(),
            [aLayerName](const Handle<inkLayer>& aLayer) -> bool
            {
               return aLayer->GetNativeType()->GetName() == aLayerName;
            });

    if (it == layerManagers[0]->layers.End())
        return {};

    return *it;
}

inline WeakHandle<inkISystemRequestsHandler>& InkSystem::GetSystemRequestsHandler()
{
    return requestsHandler;
}

inline inkISystemRequestsHandler* InkSystem::GetSystemRequestsHandlerPtr()
{
    return requestsHandler.instance;
}
}
