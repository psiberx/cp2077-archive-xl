#pragma once

#include "Red/Shared/TweakDB.hpp"

namespace Red
{
enum class PhotoModeCharacterType : uint32_t
{
    Invalid = 0,
    PlayerFemale = 1,
    PlayerMale = 2,
    NPC = 4,
};

struct PhotoModeCollisionProxy
{
    CName boneName;   // 00
    uint32_t proxyId; // 08
    uint32_t unk0C;   // 0C
};
RED4EXT_ASSERT_SIZE(PhotoModeCollisionProxy, 0x10);

struct PhotoModeCharacter
{
    Handle<gamePuppet> puppet;                                 // 00
    Handle<gameObject> object;                                 // 10
    Handle<entSimpleColliderComponent> collider;               // 20
    Handle<gamePhotoModeAttachmentSlotsListener> slotListener; // 30
    Handle<gameComponent> playerEntity;                        // 40
    void* spawnTicket;                                         // 50 - spawn::TRefCountPointer<spawn::Ticket>
    uint32_t characterIndex;                                   // 58
    PhotoModeCharacterType characterType;                      // 5C
    gamedataItemType rightHandItemType;                        // 60
    gamedataItemType leftHandItemType;                         // 64
    TweakDBID weaponSlotID;                                    // 68
    TweakDBID weaponItemID;                                    // 70
    DynArray<PhotoModeCollisionProxy> collisionProxies;        // 78
    Vector3 relativePosition;                                  // 88
    bool updateTransform;                                      // 94
    bool updateCollisionProxies;                               // 95
    bool updatePose;                                           // 96
    uint8_t pad97;                                             // 97
    CName animationNameKey;                                    // 98
    CName animationName;                                       // A0
    float animationTime;                                       // A8
    uint32_t categoryIndex;                                    // AC
    bool allowMoveUpDown;                                      // B0
    uint8_t padB1[3];                                          // B1
    Vector3 positionOffset;                                    // B4
    Vector3 rotation;                                          // C0
    bool updateLookAt;                                         // CC
    uint8_t padCD[3];                                          // CD
    CName lookAtCameraPreset;                                  // D0
    DynArray<Handle<entLookAtAddEvent>> lookAtEvents;          // D8
    bool uiInitialized;                                        // E8
    uint8_t padE9[3];                                          // E9
    float spawnedState;                                        // EC
    float categoryState;                                       // F0
    float poseState;                                           // F4
    float faceState;                                           // F8
    int32_t lookAtCameraState;                                 // FC
    float muzzleEffectEnabled;                                 // 100
    float relativeRotation;                                    // 104
    float relativeOffsetRight;                                 // 108
    float relativeOffsetForward;                               // 10C
    Quaternion spawnOrientation;                               // 110
    Vector3 spawnPosition;                                     // 120
    uint32_t state;                                            // 12C
    Handle<gameObject> lightIndicator;                         // 130
    Handle<entEntity> lightIndicatorEntity;                    // 140
    Vector3 lookAtEyesRotation;                                // 150
    Vector3 lookAtHeadRotation;                                // 15C
    Vector3 lookAtBodyRotation;                                // 168
    uint32_t lookAtBodyPart;                                   // 174
    int32_t outfitIndex;                                       // 178
    int32_t pendingPoseIndex;                                  // 17C
    bool spawnReady;                                           // 180
    uint8_t pad181[0x0F];                                      // 181
};
RED4EXT_ASSERT_SIZE(PhotoModeCharacter, 0x190);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, puppet, 0x0);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, object, 0x10);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, collider, 0x20);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, slotListener, 0x30);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, playerEntity, 0x40);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, spawnTicket, 0x50);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, characterIndex, 0x58);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, characterType, 0x5C);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, weaponSlotID, 0x68);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, weaponItemID, 0x70);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, collisionProxies, 0x78);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, relativePosition, 0x88);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, updateTransform, 0x94);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, animationNameKey, 0x98);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, animationName, 0xA0);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, animationTime, 0xA8);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, categoryIndex, 0xAC);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, allowMoveUpDown, 0xB0);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, positionOffset, 0xB4);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, rotation, 0xC0);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, updateLookAt, 0xCC);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtCameraPreset, 0xD0);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtEvents, 0xD8);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, uiInitialized, 0xE8);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtCameraState, 0xFC);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, muzzleEffectEnabled, 0x100);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, spawnOrientation, 0x110);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, spawnPosition, 0x120);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, state, 0x12C);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lightIndicator, 0x130);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lightIndicatorEntity, 0x140);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtEyesRotation, 0x150);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtHeadRotation, 0x15C);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtBodyRotation, 0x168);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, lookAtBodyPart, 0x174);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, outfitIndex, 0x178);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, pendingPoseIndex, 0x17C);
RED4EXT_ASSERT_OFFSET(PhotoModeCharacter, spawnReady, 0x180);
}

namespace Raw::PhotoModeSystem
{
using PlayerList = Core::OffsetPtr<0x130, Red::DynArray<Red::PhotoModeCharacter>>;
using PlayerBgOffset = Core::OffsetPtr<0x170, Red::Vector3>;
using Player = Core::OffsetPtr<0x140, Red::PhotoModeCharacter*>;
using CharacterList = Core::OffsetPtr<0x180, Red::DynArray<Red::PhotoModeCharacter>>;
using CharacterBgOffset = Core::OffsetPtr<0x1C0, Red::Vector3>;
using SpawnList = Core::OffsetPtr<0x1D0, Red::PhotoModeCharacter*[3]>;
using EditSlot = Core::OffsetPtr<0x370, uint32_t>;
using SpawnSlot = Core::OffsetPtr<0x374, uint32_t>;

using BackgroundViewNodeRef = Core::OffsetPtr<0x8B8, Red::TweakDBFlatAccessor<Red::CString>>;
using CameraAspectRatioLabels = Core::OffsetPtr<0xABC, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using CameraDefaultFov = Core::OffsetPtr<0x8DC, Red::TweakDBFlatAccessor<float>>;
using CameraDefaultRoll = Core::OffsetPtr<0x900, Red::TweakDBFlatAccessor<float>>;
using CameraFppPitchMax = Core::OffsetPtr<0xA80, Red::TweakDBFlatAccessor<float>>;
using CameraFppPitchMin = Core::OffsetPtr<0xA74, Red::TweakDBFlatAccessor<float>>;
using CameraFppYawMax = Core::OffsetPtr<0xA98, Red::TweakDBFlatAccessor<float>>;
using CameraFppYawMin = Core::OffsetPtr<0xA8C, Red::TweakDBFlatAccessor<float>>;
using CameraMaxDistance = Core::OffsetPtr<0x8D0, Red::TweakDBFlatAccessor<float>>;
using CameraMaxFov = Core::OffsetPtr<0x8F4, Red::TweakDBFlatAccessor<float>>;
using CameraMaxRoll = Core::OffsetPtr<0x918, Red::TweakDBFlatAccessor<float>>;
using CameraMinFov = Core::OffsetPtr<0x8E8, Red::TweakDBFlatAccessor<float>>;
using CameraMinRoll = Core::OffsetPtr<0x90C, Red::TweakDBFlatAccessor<float>>;
using CameraPresetLabels = Core::OffsetPtr<0x6A8, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using CharacterCollisionHeightList = Core::OffsetPtr<0x8AC, Red::TweakDBFlatAccessor<Red::DynArray<float>>>;
using CharacterCollisionRadiusList = Core::OffsetPtr<0x8A0, Red::TweakDBFlatAccessor<Red::DynArray<float>>>;
using CharacterCustomizableList = Core::OffsetPtr<0x888, Red::TweakDBFlatAccessor<Red::DynArray<bool>>>;
using CharacterEnabledList = Core::OffsetPtr<0x87C, Red::TweakDBFlatAccessor<Red::DynArray<bool>>>;
using CharacterExpressionChangingList = Core::OffsetPtr<0x894, Red::TweakDBFlatAccessor<Red::DynArray<bool>>>;
using CharacterForceLod0Distance = Core::OffsetPtr<0xA5C, Red::TweakDBFlatAccessor<float>>;
using CharacterHideDistance = Core::OffsetPtr<0xA50, Red::TweakDBFlatAccessor<float>>;
using CharacterLocalizedNameList = Core::OffsetPtr<0x864, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using CharacterMaxHeightAdjust = Core::OffsetPtr<0xA08, Red::TweakDBFlatAccessor<float>>;
using CharacterMaxPositionAdjust = Core::OffsetPtr<0xA14, Red::TweakDBFlatAccessor<float>>;
using CharacterMaxRotationAdjust = Core::OffsetPtr<0xA20, Red::TweakDBFlatAccessor<float>>;
using CharacterQuestFactList = Core::OffsetPtr<0x870, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using CharacterRecordList = Core::OffsetPtr<0x858, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using DisplayNumbersInUI = Core::OffsetPtr<0xAA4, Red::TweakDBFlatAccessor<bool>>;
using DofApertureDefault = Core::OffsetPtr<0x96C, Red::TweakDBFlatAccessor<float>>;
using DofApertureMax = Core::OffsetPtr<0x960, Red::TweakDBFlatAccessor<float>>;
using DofApertureMin = Core::OffsetPtr<0x954, Red::TweakDBFlatAccessor<float>>;
using DofApertureScalingDistanceEnd = Core::OffsetPtr<0x990, Red::TweakDBFlatAccessor<float>>;
using DofApertureScalingDistanceStart = Core::OffsetPtr<0x984, Red::TweakDBFlatAccessor<float>>;
using DofApertureStep = Core::OffsetPtr<0x978, Red::TweakDBFlatAccessor<float>>;
using DofFocusDistanceDefault = Core::OffsetPtr<0x93C, Red::TweakDBFlatAccessor<float>>;
using DofFocusDistanceMax = Core::OffsetPtr<0x930, Red::TweakDBFlatAccessor<float>>;
using DofFocusDistanceMin = Core::OffsetPtr<0x924, Red::TweakDBFlatAccessor<float>>;
using DofFocusDistanceStep = Core::OffsetPtr<0x948, Red::TweakDBFlatAccessor<float>>;
using DofFocusRangeScaling = Core::OffsetPtr<0x99C, Red::TweakDBFlatAccessor<float>>;
using DroneCameraPuppetNames = Core::OffsetPtr<0x84C, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;
using ExtraCollisionRadius = Core::OffsetPtr<0xA44, Red::TweakDBFlatAccessor<float>>;
using InitializationAnimationTimeMin = Core::OffsetPtr<0x8C4, Red::TweakDBFlatAccessor<float>>;
using NpcCollisionHeight = Core::OffsetPtr<0xA38, Red::TweakDBFlatAccessor<float>>;
using NpcCollisionRadius = Core::OffsetPtr<0xA2C, Red::TweakDBFlatAccessor<float>>;
using PostFXBrightnessRange = Core::OffsetPtr<0x9CC, Red::TweakDBFlatAccessor<float>>;
using PostFXChromaticAberrationRange = Core::OffsetPtr<0x9C0, Red::TweakDBFlatAccessor<float>>;
using PostFXContrastPivot = Core::OffsetPtr<0x9E4, Red::TweakDBFlatAccessor<float>>;
using PostFXContrastRange = Core::OffsetPtr<0x9D8, Red::TweakDBFlatAccessor<float>>;
using PostFXGrainMax = Core::OffsetPtr<0x9FC, Red::TweakDBFlatAccessor<float>>;
using PostFXHighlightsRange = Core::OffsetPtr<0x9F0, Red::TweakDBFlatAccessor<float>>;
using PostFXVignetteExpMax = Core::OffsetPtr<0x9A8, Red::TweakDBFlatAccessor<float>>;
using PostFXVignetteRadius = Core::OffsetPtr<0x9B4, Red::TweakDBFlatAccessor<float>>;
using StickerSlotsCount = Core::OffsetPtr<0xAB0, Red::TweakDBFlatAccessor<int32_t>>;
using VehicleForceLod0Distance = Core::OffsetPtr<0xA68, Red::TweakDBFlatAccessor<float>>;
using WeatherOptionLocKeys = Core::OffsetPtr<0x840, Red::TweakDBFlatAccessor<Red::DynArray<Red::CString>>>;

constexpr auto Activate = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_Activate,
    /* type = */ bool (*)(Red::gamePhotoModeSystem* aSystem)>();

constexpr auto Finalize = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_Finalize,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem)>();

constexpr auto Deactivate = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_Deactivate,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem)>();

constexpr auto GetAttributeValue = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_GetAttributeValue,
    /* type = */ void (*)(Red::gamePhotoModeSystem *aSystem, uint32_t aAttribute, float& aValue)>();

constexpr auto SetAttributeValue = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_SetAttributeValue,
    /* type = */ void (*)(Red::gamePhotoModeSystem *aSystem, uint32_t aAttribute, float aValue, bool aApply)>();

constexpr auto ProcessAttribute = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_ProcessAttribute,
    /* type = */ void (*)(Red::gamePhotoModeSystem *aSystem, uint32_t aAttribute)>();

constexpr auto RegisterCharacter = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_RegisterCharacter,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem,
                          uint32_t aCharacterIndex,
                          Red::DynArray<Red::PhotoModeCharacter>& aCharacterList,
                          Red::PhotoModeCharacterType aCharacterType,
                          bool aEnabled,
                          Red::DynArray<Red::gamedataItemType>& aItemTypes,
                          Red::DynArray<Red::Handle<Red::gameItemObject>>& aClothingItems)>();

constexpr auto RegisterPoses = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_RegisterPoses,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex,
                          Red::PhotoModeCharacterType aCharacterType, uint64_t a4, uint64_t a5)>();

constexpr auto RegisterWeaponPoses = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_RegisterWeaponPoses,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex,
                          Red::DynArray<Red::gamedataItemType>& aItemTypes)>();

constexpr auto PrepareCategories = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_PrepareCategories,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex, uint64_t a3)>();

constexpr auto PreparePoses = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_PreparePoses,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex, uint32_t aCategoryIndex,
                          Red::DynArray<Red::gameuiPhotoModeOptionSelectorData>& aOutPoses)>();

constexpr auto ResolveCurrentPose = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_ResolveCurrentPose,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex,
                          uint32_t* aOutCategoryIndex, uint32_t* aOutPoseIndex)>();

constexpr auto GetAvailableCategoriesCount = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_GetAvailableCategoriesCount,
    /* type = */ uint64_t (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex)>();

constexpr auto GetAvailablePosesCount = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_GetAvailablePosesCount,
    /* type = */ uint64_t (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCharacterIndex, uint32_t aCategoryIndex)>();


constexpr auto UpdatePoseDependents = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_UpdatePoseDependents,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, uint32_t aCategoryIndex, uint32_t aPoseIndex,
                          Red::PhotoModeCharacter* aCharacter, bool a5)>();

constexpr auto CalculateSpawnOffset = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_CalculateSpawnOffset,
    /* type = */ Red::Vector3* (*)(Red::gamePhotoModeSystem* aSystem, Red::Vector3* aOffset,
                                   const Red::Transform& aInitialTransform, float aDistance, bool a5,
                                   uint32_t aSlot)>();

constexpr auto CalculateGroundOffset = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_CalculateGroundOffset,
    /* type = */ float (*)(Red::gamePhotoModeSystem* aSystem, Red::Vector3* aPosition, uint64_t a4, uint64_t a5)>();

constexpr auto AdjustPuppetPosition = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_AdjustPuppetPosition,
    /* type = */ void (*)(Red::Vector3* aResult, uint64_t* a2, uint64_t* a3, uint64_t* a4, Red::Vector3* aPosition,
                          Red::Vector3* aOffset, uint64_t* a7)>();

constexpr auto SpawnCharacter = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_SpawnCharacter,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, Red::PhotoModeCharacter* aCharacter,
                          const Red::Transform& aSpawnTransform, uint64_t a5)>();

constexpr auto ApplyPuppetTransforms = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_ApplyPuppetTransforms,
    /* type = */ void (*)(Red::gamePhotoModeSystem* aSystem, Red::DynArray<Red::PhotoModeCharacter>& aCharacterList,
                          uint8_t aCharacterGroup)>();

constexpr auto SetRelativePosition = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_SetRelativePosition,
    /* type = */ void (*)(Red::gamePhotoModeSystem *aSystem, void* a2, uint8_t a3, uint8_t aCharacterGroup)>();

constexpr auto SyncRelativePosition = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeSystem_SyncRelativePosition,
    /* type = */ void (*)(Red::gamePhotoModeSystem *aSystem, bool a2)>();
}

namespace Raw::PhotoModeMenuController
{
constexpr auto AddMenuItem = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_AddMenuItem,
    /* type = */ void (*)(Red::gameuiPhotoModeMenuController* aController, const Red::CName& aEventName, void* aRet,
                          const Red::CString& aLabel, const uint32_t& aAttribute, const uint32_t& aPage)>();

constexpr auto SetAttributeEnabled = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_SetAttributeEnabled,
    /* type = */ void (*)(Red::gameuiPhotoModeMenuController* aController, uint32_t aAttribute, bool aEnabled)>();

constexpr auto SetupScrollBar = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_SetupScrollBar,
    /* type = */ bool (*)(void* aCallback, uint64_t aEvent, uint8_t& a3, uint32_t& aAttribute, float& aStartValue,
                          float& aMinValue, float& aMaxValue, float& aStep, bool& aShowPercents)>();

constexpr auto SetupOptionSelector = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_SetupOptionSelector,
    /* type = */ bool (*)(void* aCallback, uint64_t aEvent, uint8_t& a3, uint32_t& aAttribute,
                          Red::DynArray<Red::gameuiPhotoModeOptionSelectorData>& aElements,
                          int32_t& aDefaultIndex, bool& aApply)>();

constexpr auto SetupGridSelector = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_SetupGridSelector,
    /* type = */ bool (*)(void* aCallback, uint64_t aEvent, uint8_t& a3, uint32_t& aAttribute,
                          Red::DynArray<Red::gameuiPhotoModeOptionGridButtonData>& aElements,
                          uint32_t& aElementsCount, uint32_t& aElementsInRow)>();

constexpr auto ForceAttributeVaulue = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_ForceAttributeVaulue,
    /* type = */ bool (*)(void* aCallback, uint64_t aEvent, uint8_t& a3, uint32_t& aAttribute,
                          float& aValue, bool& aApply)>();

constexpr auto SetNpcImageCallback = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_SetNpcImageCallback,
    /* type = */ void (*)(void* aCallback, uint32_t aCharacterIndex, Red::ResourcePath aAtlasPath,
                          Red::CName aImagePart, int32_t aImageIndex)>();

constexpr auto FireSetupOptionSelectorEvent = Core::RawFunc<
    /* addr = */ Red::AddressLib::PhotoModeMenuController_FireSetupOptionSelectorEvent,
    /* type = */ void (*)(Red::gameuiPhotoModeMenuController* aController,
                          const Red::gameuiSetupOptionSelectorForAttributeEvent& aEvent)>();
}
