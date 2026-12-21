#pragma once

namespace Red
{
struct CRenderCommandHandler;

struct CRenderInterface
{
    static CRenderInterface* Get();
    static CRenderCommandHandler* GetCommands();

    uint8_t unk00[0x70];                   // 00
    CRenderCommandHandler* commandHandler; // 70
};

struct HighlightParams
{
    bool seeThroughWalls; // 00
    uint8_t patternType;  // 01
    uint8_t fillIndex;    // 02
    uint8_t outlineIndex; // 03
    float opacity;        // 04
    bool forced;          // 08
};

struct RenderProxyHandle
{
    static constexpr uint8_t VisibleFlag = 0x02;
    static constexpr uint8_t VisibleMask = 0x06;
    static constexpr uint8_t AttachedFlag = 0x01;

    virtual ~RenderProxyHandle() = 0; // 00

    [[nodiscard]] bool IsVisible() const;

    void SetVisibility(bool aVisible);
    void SetHighlightParams(const HighlightParams& aParams);
    void SetScanningState(rendPostFx_ScanningState aState);
    void SetMeshMaterialOverlay(const TRenderPtr<>& aMaterial, const TRenderPtr<>& aNormal, uint8_t aMode);

    void* scene;                            // 08
    IRenderProxy* renderProxy;              // 10
    void* unk18;                            // 18
    uint8_t unk20;                          // 20
    uint8_t unk21;                          // 21
    rendPostFx_ScanningState scanningState; // 22
    uint8_t flags;                          // 23
    uint8_t unk24[0x28 - 0x24];             // 24
};
RED4EXT_ASSERT_SIZE(RenderProxyHandle, 0x28);
RED4EXT_ASSERT_OFFSET(RenderProxyHandle, scene, 0x8);
RED4EXT_ASSERT_OFFSET(RenderProxyHandle, renderProxy, 0x10);
RED4EXT_ASSERT_OFFSET(RenderProxyHandle, scanningState, 0x22);
RED4EXT_ASSERT_OFFSET(RenderProxyHandle, flags, 0x23);

using RenderProxyPtr = SharedPtr<RenderProxyHandle>;

}

namespace Raw::CRenderInterface
{
constexpr auto Instance = Core::RawPtr<
    /* addr = */ Red::AddressLib::Render_Instance,
    /* type = */ Red::CRenderInterface*>();
}

namespace Raw::CRenderCommandHandler
{
constexpr auto SetVisionModeScanning = Core::RawVFunc<
    /* offset = */ 0x2E0,
    /* type = */ void (*)(Red::CRenderCommandHandler* aHandler, const void* aScene, const void* aProxy,
                          Red::rendPostFx_ScanningState aState)>();

constexpr auto SetMeshMaterialOverlay = Core::RawVFunc<
    /* offset = */ 0x348,
    /* type = */ void (*)(Red::CRenderCommandHandler* aHandler, const void* aProxy, const Red::TRenderPtr<>& aMaterial,
                          const Red::TRenderPtr<>& aNormal, uint8_t aMode)>();
}

namespace Raw::RenderProxyHandle
{
constexpr auto UpdateVisibility = Core::RawFunc<
    /* addr = */ Red::AddressLib::RenderProxy_UpdateVisibility,
    /* type = */ void (*)(Red::RenderProxyHandle* aProxy)>();

constexpr auto SetHighlightParams = Core::RawFunc<
    /* addr = */ Red::AddressLib::RenderProxy_SetHighlightParams,
    /* type = */ uint8_t (*)(Red::RenderProxyHandle* aProxy, const Red::HighlightParams& aParams)>();
}

namespace Raw::VisionModeSystem
{
constexpr auto SetBraindanceMode = Core::RawFunc<
    /* addr = */ Red::AddressLib::VisionModeSystem_SetBraindanceMode,
    /* type = */ void (*)(void* aSystem, uint32_t aMode)>();
}

namespace Red
{
inline CRenderInterface* CRenderInterface::Get()
{
    return Raw::CRenderInterface::Instance;
}

inline CRenderCommandHandler* CRenderInterface::GetCommands()
{
    return Get()->commandHandler;
}

inline bool RenderProxyHandle::IsVisible() const
{
    return (flags & VisibleMask) == VisibleMask;
}

inline void RenderProxyHandle::SetVisibility(bool aVisible)
{
    const auto prevFlags = flags;

    flags = static_cast<uint8_t>((prevFlags & ~VisibleFlag) | (aVisible ? VisibleFlag : 0));

    const bool wasVisible = (prevFlags & VisibleMask) == VisibleMask;
    const bool isVisible = (flags & VisibleMask) == VisibleMask;

    if (wasVisible != isVisible)
    {
        Raw::RenderProxyHandle::UpdateVisibility(this);
    }
}

inline void RenderProxyHandle::SetHighlightParams(const HighlightParams& aParams)
{
    Raw::RenderProxyHandle::SetHighlightParams(this, aParams);
}

inline void RenderProxyHandle::SetScanningState(rendPostFx_ScanningState aState)
{
    if (scanningState != aState)
    {
        const auto prevFlags = flags;
        scanningState = aState;

        if ((prevFlags & VisibleMask) == VisibleMask && (prevFlags & AttachedFlag) != 0)
        {
            Raw::CRenderCommandHandler::SetVisionModeScanning(CRenderInterface::GetCommands(), &scene, &renderProxy, aState);
        }
    }
}

inline void RenderProxyHandle::SetMeshMaterialOverlay(const TRenderPtr<>& aMaterial, const TRenderPtr<>& aNormal,
                                                       uint8_t aMode)
{
    Raw::CRenderCommandHandler::SetMeshMaterialOverlay(CRenderInterface::GetCommands(), &renderProxy, aMaterial, aNormal, aMode);
}
}
