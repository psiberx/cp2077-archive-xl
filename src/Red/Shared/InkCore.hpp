#pragma once

namespace Red
{
struct EventManager {};
}

namespace Raw::inkLayer
{
using EventBroker = Core::OffsetPtr<0xA8, void*>;

constexpr auto AttachLibraryInstance = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLayer_AttachLibraryInstance,
    /* type = */ void (*)(Red::inkLayer* aLayer,
                          const Red::Handle<Red::inkWidgetLibraryItemInstance>& aInstance,
                          const Red::Handle<Red::inkWidgetLibraryResource>& aLibrary)>();
}

namespace Raw::inkLayerProxy
{
constexpr auto RegisterListener = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLayerProxy_RegisterListener,
    /* type = */ void (*)(Red::inkLayerProxy* aLayer, const Red::Handle<Red::IScriptable>& aListener)>();
}

namespace Raw::inkWidget
{
using EventManager = Core::OffsetPtr<0x50, Red::EventManager>;

constexpr auto GetChildren = Core::RawVFunc<
    /* addr = */ 0x110,
    /* type = */ Red::inkMultiChildren* (Red::inkWidget::*)()>();

constexpr auto GetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_GetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto SetLayer = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_SetLayer,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::Handle<Red::inkLayerProxy>& aProxy)>();

constexpr auto ScriptReparent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptReparent,
    /* type = */ void (*)(Red::inkWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();

constexpr auto TriggerEvent = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_TriggerEvent,
    /* type = */ bool (*)(void* aManager, Red::CName aName, Red::Handle<Red::Event> aObject)>();

constexpr auto SpawnFromLibrary = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_SpawnFromLibrary,
    /* type = */ void (*)(Red::Handle<Red::inkWidgetLibraryItemInstance>& aOut,
                          const Red::Handle<Red::inkWidget>& aParent,
                          const Red::Handle<Red::inkWidgetLibraryResource>& aLibrary,
                          Red::CName aItemName)>();
}

namespace Raw::inkCompoundWidget
{
constexpr auto ScriptAddChild = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkWidget_ScriptAddChild,
    /* type = */ void (*)(Red::inkCompoundWidget* aWidget, Red::CStackFrame* aFrame, void*, void*)>();
}

namespace Raw::inkImageWidget
{
constexpr auto SetDynamicAtlas = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicAtlas,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::inkTextureAtlas>& aAtlas)>();

constexpr auto SetDynamicTexture = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkImageWidget_SetDynamicTexture,
    /* type = */ void (*)(Red::inkImageWidget* aWidget, const Red::Handle<Red::DynamicTexture>& aTexture)>();
}

namespace Raw::inkLogicController
{
constexpr auto OnInitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnInitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnUninitialize = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnUninitialize,
    /* type = */ void (*)(Red::inkLogicController* aController)>();

constexpr auto OnArrangeChildrenComplete = Core::RawFunc<
    /* addr = */ Red::AddressLib::InkLogicController_OnArrangeChildrenComplete,
    /* type = */ void (*)(Red::inkLogicController* aController)>();
}

namespace Red
{
template<typename T>
Handle<T> GetClosestWidget(const Handle<inkWidget>& aWidget)
{
    auto closestWidget = aWidget;

    while (true)
    {
        if (!closestWidget)
        {
            break;
        }

        if (auto typeWidget = Cast<T>(closestWidget))
        {
            return typeWidget;
        }

        {
            std::shared_lock _(aWidget->parentLock);
            closestWidget = closestWidget->parentWidget.Lock();
        }
    }

    return closestWidget;
}

template<typename T>
T* GetClosestWidget(inkWidget* aWidget)
{
    auto closestWidget = aWidget;

    while (true)
    {
        if (!closestWidget)
        {
            break;
        }

        if (auto typeWidget = Cast<T>(closestWidget))
        {
            return typeWidget;
        }

        {
            std::shared_lock _(aWidget->parentLock);
            closestWidget = closestWidget->parentWidget.Lock();
        }
    }

    return nullptr;
}

inline DynArray<Handle<inkWidget>> CollectWidgets(const Handle<inkWidget>& aRoot)
{
    DynArray<Handle<inkWidget>> result;

    Core::Vector<std::pair<inkWidget*, uint32_t>> stack;
    stack.emplace_back(aRoot, 0);

    while (!stack.empty())
    {
        auto [widget, step] = stack.back();
        stack.pop_back();

        auto children = Raw::inkWidget::GetChildren(widget);
        if (!children || step >= children->GetNumChildren())
        {
            result.PushBack(ToHandle(widget));
        }
        else
        {
            stack.emplace_back(widget, step + 1);
            stack.emplace_back(children->GetChildPtrByIndex(step), 0);
        }
    }

    return result;
}

inline DynArray<Handle<inkWidgetLogicController>> CollectControllers(const Handle<inkWidget>& aWidget)
{
    DynArray<Handle<inkWidgetLogicController>> result;

    if (aWidget->logicController)
    {
        result.PushBack(aWidget->logicController);
    }

    for (const auto& controller : aWidget->secondaryControllers)
    {
        result.PushBack(controller);
    }

    return result;
}
}
