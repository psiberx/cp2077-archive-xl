#pragma once

// clang-format off

namespace Red::AddressLib
{
constexpr uint32_t Main = 240386859; // symbol: wWinMain

constexpr uint32_t QuestLoader_ProcessPhaseResource = 790570700; // quest::QuestResourceLoader::OnLoaded

constexpr uint32_t ExecuteProcess = 2203918127; // symbol: CProcessRunner::Run
constexpr uint32_t InvokeSCC = 2746819158;
constexpr uint32_t LogChannel = 3083410640; // symbol: funcLogChannel
// constexpr uint32_t UnpackFloat = 88935777; // symbol: Float16Compressor::Decompress
constexpr uint32_t GetScriptGameInstance = 1559305924; // symbol: funcGetGameInstance

constexpr uint32_t AIWorkspotManager_RegisterSpots = 2515346652; // symbol: AI::WorkspotManager::RegisterSpotsPersistentData

constexpr uint32_t AnimatedComponent_InitializeAnimations = 2855474741; // symbol: ent::AnimatedComponent::RecreateFinalAnimationSetup

constexpr uint32_t AppearanceChanger_ComputePlayerGarment = 3243419919;
constexpr uint32_t AppearanceChanger_GetBaseMeshOffset = 4219677283; // symbol: garment::GetGarmentSortingIndex
constexpr uint32_t AppearanceChanger_GetSuffixes = 63057648;
constexpr uint32_t AppearanceChanger_GetSuffixValue = 3294244838;
constexpr uint32_t AppearanceChanger_RegisterPart = 3169139695; // symbol: ent::Assembler::AddAppearancePart
constexpr uint32_t AppearanceChanger_SelectAppearanceName = 2770550105; // symbol: game::ItemFactoryUtils::PickAppearanceFromVisualTags

constexpr uint32_t AppearanceChangeSystem_ChangeAppearance1 = 735526026; // symbol: world::RuntimeSystemEntityAppearanceChanger::ScheduleAppearanceChange
constexpr uint32_t AppearanceChangeSystem_ChangeAppearance2 = 386815609; // symbol: world::RuntimeSystemEntityAppearanceChanger::ScheduleSynchronizedAppearanceChanges

constexpr uint32_t AppearanceDefinition_ExtractPartComponents = 39206067; // symbol: appearance::InstantiateComponents

constexpr uint32_t AppearanceNameVisualTagsPreset_GetVisualTags = 1186798404; // symbol: game::VisualTagHelper::GetCachedVisualTags

constexpr uint32_t AppearanceResource_GetAppearance = 549398675; // symbol: appearance::AppearanceResource::GetAppearance
constexpr uint32_t AppearanceResource_PostLoad = 3141736993; // symbol: appearance::AppearanceResource::OnPostLoad

constexpr uint32_t AttachmentSlots_InitializeSlots = 3224838039; // symbol: game::AttachmentSlots::InitializeSlots

constexpr uint32_t Camera_ProjectPoint = 1517361120; // symbol: CRenderCamera::ProjectWorldToScreen

constexpr uint32_t CBaseEngine_InitEngine = 3273923080; // symbol: CBaseEngine::OnRootSystemInitialization
constexpr uint32_t CBaseEngine_InvokeSCC = 2746819158;
constexpr uint32_t CBaseEngine_LoadGatheredResources = 3729789488; // symbol: CBaseEngine::LoadEngineGatheredResources
constexpr uint32_t CBaseEngine_LoadScripts = 280894982; // symbol: CBaseEngine::LoadScripts
constexpr uint32_t CBaseEngine_ProcessMainLoopFrame = 1875906465; // symbol: CBaseEngine::ProcessMainLoopFrame
constexpr uint32_t CBaseEngine_Shutdown = 2857110166; // symbol: CBaseEngine::Shutdown

constexpr uint32_t CBaseFunction_InternalExecute = 2744524784; // symbol: rtti::Function::InternalCallNative

constexpr uint32_t CGameFramework_InitializeGameInstance = 4007601841;

constexpr uint32_t CharacterCustomizationFeetController_OnSlotUpdated = 2438273506; // symbol: game::ui::CharacterCustomizationFeetController::OnSlotUpdated

constexpr uint32_t CharacterCustomizationGenitalsController_CheckState = 2347184335; // symbol: game::ui::CharacterCustomizationGenitalsController::IsBodyCovered
constexpr uint32_t CharacterCustomizationGenitalsController_OnAttach = 1782982010; // symbol: game::ui::CharacterCustomizationGenitalsController::OnAttach

constexpr uint32_t CharacterCustomizationHairstyleController_CheckState = 2652844338;
constexpr uint32_t CharacterCustomizationHairstyleController_OnDetach = 2249860539; // symbol: game::ui::CharacterCustomizationHeadPartsController::OnDetach

constexpr uint32_t CharacterCustomizationHelper_GetHairColor = 3414699684; // symbol: game::ItemFactoryUtils::ResolveHairColorAppearanceName

constexpr uint32_t CharacterCustomizationState_GetArmsAppearances1 = 110771572; // symbol: game::ui::CharacterCustomizationState::GetArmsCustomization
constexpr uint32_t CharacterCustomizationState_GetArmsAppearances2 = 4059182261; // symbol: game::ui::CharacterCustomizationState::GetArmsCustomization
constexpr uint32_t CharacterCustomizationState_GetBodyAppearances1 = 4014159024; // symbol: game::ui::CharacterCustomizationState::GetBodyCustomization
constexpr uint32_t CharacterCustomizationState_GetBodyAppearances2 = 56573295; // symbol: game::ui::CharacterCustomizationState::GetBodyCustomization
constexpr uint32_t CharacterCustomizationState_GetHeadAppearances1 = 4051123539; // symbol: game::ui::CharacterCustomizationState::GetHeadCustomization
constexpr uint32_t CharacterCustomizationState_GetHeadAppearances2 = 3766105236; // symbol: game::ui::CharacterCustomizationState::GetHeadCustomization

constexpr uint32_t CharacterCustomizationSystem_GetResource = 4275058446; // symbol: game::ui::CharacterCustomizationSystem::GetCharacterCustomizationInfoResource
constexpr uint32_t CharacterCustomizationSystem_Initialize = 2343126786; // symbol: game::ui::CharacterCustomizationSystem::SetCustomizationOptionsResource
constexpr uint32_t CharacterCustomizationSystem_InitializeAppOption = 1092645213;
constexpr uint32_t CharacterCustomizationSystem_InitializeMorphOption = 3776734053;
constexpr uint32_t CharacterCustomizationSystem_InitializeSwitcherOption = 2229107513;
constexpr uint32_t CharacterCustomizationSystem_Uninitialize = 402202441; // symbol: game::ui::CharacterCustomizationSystem::ResetCustomizationOptionsResource

constexpr uint32_t CMesh_AddStubAppearance = 555290091; // symbol: CMesh::CreateDefaultAppearance
constexpr uint32_t CMesh_FindAppearance = 3007126651; // symbol: CMesh::GetAppearanceInternal
constexpr uint32_t CMesh_LoadMaterialsAsync = 479081020;
constexpr uint32_t CMesh_PostLoad = 2272530537; // symbol: CMesh::OnPostLoad
constexpr uint32_t CMesh_ShouldPreloadAppearances = 503977943; // symbol: CMesh::IsRenderMaterialSetupForAllAppearancesPreloaded

constexpr uint32_t CommunitySystem_Update = 1559565515; // symbol: game::CommunitySystem::ProcessPendingRequests

constexpr uint32_t DynamicBuffer_ResizeBuffer = 2057311186; // symbol: red::DynamicBuffer::ResizeBuffer

constexpr uint32_t EngineConfig_GetInstance = 3182170505; // symbol: Config::GetConfigSystem

// constexpr uint32_t EngineConfigStore_GetVar = 3758823966; // symbol: Config::CConfigVarRegistry::Find

constexpr uint32_t EngineTime_Frequency = 3151104823; // symbol: EngineTime::s_timerFreqDbl

constexpr uint32_t Entity_Assemble = 2182550867; // symbol: ent::Entity::Assemble
constexpr uint32_t Entity_Attach = 4248638169; // symbol: ent::Entity::Attach
constexpr uint32_t Entity_Detach = 2263681375; // symbol: ent::Entity::Detach
constexpr uint32_t Entity_Dispose = 2515274237; // symbol: ent::Entity::Dispose
constexpr uint32_t Entity_Initialize = 3490519617; // symbol: ent::Entity::Initialize
constexpr uint32_t Entity_Reassemble = 1560690857;
constexpr uint32_t Entity_ResolveRecordID = 525805301; // symbol: game::PuppetBase::FindCharacterRecordID
constexpr uint32_t Entity_Uninitialize = 3596356635; // symbol: ent::Entity::Uninitialize

constexpr uint32_t GameObject_OnRequestComponents = 2699237869; // symbol: game::Object::OnRequestComponents

constexpr uint32_t GameModService_OnReassembleAppearance = 3173980659; // symbol: gamemod::GameModService::OnReassembleAppearance(gamemod::GameModService *this, struct ent::Entity *a2)

constexpr uint32_t EntityBuilder_ComponentsExtractionJob = 489494088; // job: EntityBuilder_ExtractComponents
constexpr uint32_t EntityBuilder_ScheduleComponentsExtraction = 286399256; // symbol: ent::EntityBuilder::ScheduleComponentsExtraction

// constexpr uint32_t EntityID_ToStringDEBUG = 3457552837; // symbol: ent::EntityID::ToDebugString

constexpr uint32_t EntitySpawner_SpawnEntity = 3068279668; // symbol: ent::EntitySpawnService::SpawnEntity
constexpr uint32_t EntitySpawner_SpawnFromTemplate = 2509382878; // symbol: spawn::Set::SpawnObject

constexpr uint32_t EntityTemplate_FindAppearance = 36838056; // symbol: ent::EntityTemplate::GetAppearance
constexpr uint32_t EntityTemplate_OnLoad = 2741376473; // symbol: ent::EntityTemplate::OnPostLoad

constexpr uint32_t ExtensionLoader_AddConfig = 3288537620; // symbol: gamemod::ExtensionLoader::AddConfig
constexpr uint32_t ExtensionLoader_Configure = 1778061298; // symbol: gamemod::ExtensionLoader::Configure

constexpr uint32_t ExtensionService_Bootstrap = 2729382209; // symbol: gamemod::ExtensionService::OnBootstrap
constexpr uint32_t ExtensionService_Shutdown = 2436305119; // symbol: gamemod::ExtensionService::OnShutdown

constexpr uint32_t FactoryIndex_LoadFactoryAsync = 1931943018; // symbol: ent::GenericListFactory::ParseFile
constexpr uint32_t FactoryIndex_ResolveFactory = 3139705165; // symbol: ent::GenericListFactory::LookupNameInternal

// constexpr uint32_t FileSystem_Close = 633872857; // symbol: red::UniquePtr<ink::ICameraDescriptor, red::memory::DefaultUniquePtrDestructor>::~UniquePtr<ink::ICameraDescriptor, red::memory::DefaultUniquePtrDestructor>
constexpr uint32_t FileSystem_Instance = 3788966949; // symbol: GFileManager

constexpr uint32_t GameApplication_InitResourceDepot = 2923109755; // symbol: app::AppInstance::Initialize_ResourceDepot

constexpr uint32_t GarmentAssembler_ExtractComponentsJob = 3273676055;
constexpr uint32_t GarmentAssembler_FindState = 2594581880; // symbol: game::GarmentItemAggregator::GetOwnerAppearanceDataForEditing
constexpr uint32_t GarmentAssembler_OnGameDetach = 709304039; // symbol: game::ItemFactorySystemLowLevel::WorldPendingDetach
constexpr uint32_t GarmentAssembler_ProcessGarment = 3456328523; // symbol: garment::GarmentLoadingToken::Internal_LoadGarment
constexpr uint32_t GarmentAssembler_ProcessMorphedMesh = 1567972572; // symbol: garment::GarmentLoadingToken::Internal_SetLoadedMesh
constexpr uint32_t GarmentAssembler_ProcessSkinnedMesh = 1663588463; // symbol: garment::GarmentLoadingToken::Internal_SetLoadedMesh

constexpr uint32_t GarmentAssemblerState_AddParts = 1925458827; // symbol: game::GarmentItemAggregator::OwnerAppearanceData::AddParts
constexpr uint32_t GarmentAssemblerState_AddPartsOverride = 3588501123; // symbol: game::GarmentItemAggregator::OwnerAppearanceData::AddPartsOverride
constexpr uint32_t GarmentAssemblerState_AddPartsCustomOverride = 3171300420; // symbol: game::GarmentItemAggregator::OwnerAppearanceData::AddPartsCustomOverride
constexpr uint32_t GarmentAssemblerState_RemoveParts = 3996719784; // symbol: game::GarmentItemAggregator::OwnerAppearanceData::RemoveParts
constexpr uint32_t GarmentAssemblerState_RemovePartsOverride = 3850509800; // symbol: game::GarmentItemAggregator::OwnerAppearanceData::RemovePartsOverride

constexpr uint32_t GlobalNodeIDPathRegistry_GetInstance = 1366627341; // symbol: world::GlobalNodeIDPathRegistry::GetInstance
constexpr uint32_t GlobalNodeIDPathRegistry_Resolve = 61149896; // symbol: world::GlobalNodeIDPathRegistry::Resolve

constexpr uint32_t IComponent_ScriptToggle = 1412242314; // symbol: ent::IComponent::funcToggle
// constexpr uint32_t IComponent_Toggle = 3370191745; // symbol: ent::IComponent::Enable

constexpr uint32_t IMaterial_GetRenderData = 3016235445; // symbol: IMaterial::GetRenderResource

constexpr uint32_t ImpostorComponent_OnAttach = 4002093843; // symbol: game::ImpostorComponent::OnAttach

constexpr uint32_t InkDrawArea_GetBoundingRect = 446829303; // symbol: ink::DrawArea::GetBoundaryRect

constexpr uint32_t InkImageWidget_SetDynamicAtlas = 1385437203; // symbol: ink::ImageWidget::SetAtlas
constexpr uint32_t InkImageWidget_SetDynamicTexture = 736107298; // symbol: ink::ImageWidget::SetDynamicTexture

constexpr uint32_t InkTextureAtlas_AddPart = 23859798; // symbol: ink::TextureAtlas::AddPart

constexpr uint32_t InkLayer_AttachLibraryInstance = 2019635589; // symbol: ink::Layer::SetupSpawnedWidgetLibrary

constexpr uint32_t InkLayerProxy_RegisterListener = 3807910413; // symbol: ink::LayerProxy::RegisterListener

constexpr uint32_t InkLogicController_OnArrangeChildrenComplete = 3589084925; // symbol: ink::WidgetLogicController::OnArrangeChildrenComplete
constexpr uint32_t InkLogicController_OnInitialize = 2671382832; // symbol: ink::WidgetLogicController::Initialize
constexpr uint32_t InkLogicController_OnUninitialize = 3367571987; // symbol: ink::WidgetLogicController::Uninitialize

constexpr uint32_t inkPointerHandler_Create = 630009171; // symbol: red::CreateSharedPtr<ink::HittestGrid>
// constexpr uint32_t inkPointerHandler_Override = 4279316794; // symbol: ink::HittestGrid::InsertCustomHitTester
constexpr uint32_t inkPointerHandler_Reset = 3695579637; // symbol: ink::HittestGrid::ClearGrid

constexpr uint32_t InkSpawner_FinishAsyncSpawn = 4097515464;

constexpr uint32_t InkSystem_Instance = 2635337807;
constexpr uint32_t InkSystem_ProcessCharacterEvent = 4284882427; // symbol: ink::InkSystem::ProcessVisibleCharacterEvent
constexpr uint32_t InkSystem_ProcessInputEvents = 673454961; // symbol: ink::InkSystem::ProcessInput
constexpr uint32_t InkSystem_EnhancedScriptSupportFlag = 2844528948;
constexpr uint32_t InkSystem_ControllerInjectionFlag = 2890273101;

constexpr uint32_t InkWidget_Draw = 1737035665; // symbol: ink::Widget::Draw
constexpr uint32_t InkWidget_GetLayer = 1667176558; // symbol: ink::Widget::GetLayerInterface
// constexpr uint32_t InkWidget_IsVisible = 3227716428; // symbol: ink::Widget::GetVisible
constexpr uint32_t InkWidget_ScriptAddChild = 3593805857; // symbol: ink::CompoundWidget::funcAddChildWidget
constexpr uint32_t InkWidget_ScriptReparent = 492509908; // symbol: ink::Widget::funcReparent
constexpr uint32_t InkWidget_SetLayer = 2516523266; // symbol: ink::Widget::SetLayerInterface
constexpr uint32_t InkWidget_SpawnFromLibrary = 111687851; // symbol: ink::SpawnChildFromLibrary
constexpr uint32_t InkWidget_TriggerEvent = 3357288308; // symbol: ink::EventsManager::CallEvent<THandle<ink::PointerEvent>>

// constexpr uint32_t InkWidgetContext_AddWidget = 2526158623; // symbol: ink::RecordHittestGeometry
// constexpr uint32_t InkWidgetContext_Clone = 3823045541; // symbol: ink::DrawArguments::DrawArguments

constexpr uint32_t InkWidgetLibrary_AsyncSpawnFromExternal = 225197914; // symbol: ink::WidgetLibraryResource::AsyncSpawnExternalLibraryItem
constexpr uint32_t InkWidgetLibrary_AsyncSpawnFromLocal = 2342073570; // symbol: ink::WidgetLibraryResource::AsyncSpawnLibraryItem
constexpr uint32_t InkWidgetLibrary_FindExternalLibrary = 2756653218; // symbol: ink::WidgetLibraryResource::FindExternalWidgetLibraryResource
constexpr uint32_t InkWidgetLibrary_SpawnFromExternal = 506278179; // symbol: ink::WidgetLibraryResource::SpawnExternalLibraryItem
constexpr uint32_t InkWidgetLibrary_SpawnFromLocal = 1158555307; // symbol: ink::WidgetLibraryResource::SpawnLibraryItem

// constexpr uint32_t InkWindow_ctor = 1410271027; // symbol: ink::Window::Window
constexpr uint32_t InkWindow_dtor = 1413416760; // symbol: ink::Window::~Window
// constexpr uint32_t InkWindow_IsPointerVisible = 2091454561; // symbol: ink::VirtualWindow::IsCursorVisible
// constexpr uint32_t InkWindow_SetPointerVisibility = 3741389418; // symbol: ink::VirtualWindow::SetCursorVisibility
constexpr uint32_t InkWindow_SetPointerWidget = 621352754; // symbol: ink::VirtualWindow::SetCursor
constexpr uint32_t InkWindow_TogglePointerInput = 1797656531; // symbol: ink::Window::SetWindowInteractive

constexpr uint32_t InkWorldLayer_UpdateComponents = 2254060789;

constexpr uint32_t IPlacedComponent_SetTransform = 1828854026; // symbol: ent::IPlacedComponent::SetLocalTransform

constexpr uint32_t IScriptable_CheckClass = 2487884020; // symbol: IScriptable::funcIsA
constexpr uint32_t IScriptable_CheckExactClass = 1797004238; // symbol: IScriptable::funcIsExactlyA

constexpr uint32_t ObjectTools_CopyObject = 1464082319; // symbol: tools::CopyObject

constexpr uint32_t ItemFactoryAppearanceChangeRequest_LoadAppearance = 3392610574; // symbol: game::GarmentItemFactoryAppearanceChangeRequest::DoStartLoadAppearanceResource
constexpr uint32_t ItemFactoryAppearanceChangeRequest_LoadTemplate = 1291460507; // symbol: game::GarmentItemFactoryAppearanceChangeRequest::DoStartLoadEntityResource

constexpr uint32_t ItemFactoryRequest_LoadAppearance = 3659799256; // symbol: game::GarmentItemFactoryRequest::DoStartLoadAppearanceResource

constexpr uint32_t JobCompletionDeferral_TryFinish = 4221178598; // symbol: job::CompletionDeferral::TryFinishDeferral

constexpr uint32_t JobDispatcher_Instance = 1508445968; // symbol: job::prv::gDispatcher
constexpr uint32_t JobDispatcher_Wait = 1883184116; // symbol: job::prv::Dispatcher::FlushCounter

constexpr uint32_t JournalManager_LoadJournal = 1964512489; // symbol: game::JournalManager::LoadTreeAsync
constexpr uint32_t JournalManager_TrackQuest = 3274382593; // symbol: game::JournalManager::TrackQuestEntry

constexpr uint32_t JournalRootFolderEntry_Initialize = 1945256833; // symbol: game::JournalRootFolderEntry::Initialize

constexpr uint32_t JournalTree_ProcessJournalIndex = 2052144225; // symbol: game::JournalTree::LoadFromIndexResource

constexpr uint32_t Localization_LoadLipsyncs = 1488657506; // symbol: scn::SceneInstanceResources::LoadLipsyncMapping
constexpr uint32_t Localization_LoadOnScreens = 3550098299;
constexpr uint32_t Localization_LoadSubtitles = 772484645;
constexpr uint32_t Localization_LoadVoiceOvers = 4223669659;

constexpr uint32_t MappinSystem_GetMappinData = 3603701972;
constexpr uint32_t MappinSystem_GetPoiData = 2918455690;
constexpr uint32_t MappinSystem_OnStreamingWorldLoaded = 140387944; // symbol: game::mappins::MappinSystem::OnStreamingWorldLoaded

constexpr uint32_t MeshAppearance_LoadMaterialSetupAsync = 1419388740; // symbol: mesh::MeshAppearance::IssueLoadRenderMaterialSetup

constexpr uint32_t MeshMaterialBuffer_LoadMaterialAsync = 1609519068;

constexpr uint32_t MorphTargetManager_ApplyMorphTarget = 633871992; // symbol: ent::MorphTargetManagerComponent::SetTargetWeightWithNormalize

constexpr uint32_t MorphTargetMesh_PostLoad = 1523127443; // symbol: MorphTargetMesh::OnPostLoad

constexpr uint32_t NodeRef_Create = 3491172781; // symbol: world::NodeRef::Parse

constexpr uint32_t ObjectSerializer_Prepare = 1944983789; // symbol: red::PackageBuilder::Initialize
constexpr uint32_t ObjectSerializer_ReadFromStrean = 125247621; // symbol: save::LoadSerializable
constexpr uint32_t ObjectSerializer_WriteToBuffer = 2646156567;

constexpr uint32_t PersistencySystem_SetPersistentStateData = 546121377;

constexpr uint32_t PersistentObject_InitializeState = 3442350580; // symbol: game::IPersistentObject::InitPersistentState

constexpr uint32_t PhysicsGeometry_Destruct = 4084208396; // symbol: physics::PhysXGeometryWrapper::Deconstruct
// constexpr uint32_t PhysicsGeometry_FixOrientation = 3480428029; // symbol: physics::PhysXGeometryWrapper::AdjustCapsuleOrientation
// constexpr uint32_t PhysicsGeometry_GetBoundingBox = 1323310044; // symbol: physics::PhysXGeometryWrapper::CalcWorldBounds

constexpr uint32_t PhysicsProxy_GetActorPhysxPtr = 814094301; // symbol: physics::GetPxRigidActor
// constexpr uint32_t PhysicsProxy_GetActorWorldTransform = 391385890; // symbol: physics::GetTransform
constexpr uint32_t PhysicsProxy_GetHitObject = 2394822845; // symbol: physics::GetClientData
// constexpr uint32_t PhysicsProxy_GetNumActors = 1627852665; // symbol: physics::GetNumSubObjects
// constexpr uint32_t PhysicsProxy_GetNumShapes = 472845746; // symbol: physics::GetNbShapes
constexpr uint32_t PhysicsProxy_GetShapeGeometry = 578361242; // symbol: physics::GetGeometry
constexpr uint32_t PhysicsProxy_GetShapeLocalTransform = 2380600610; // symbol: physics::GetShapeLocalPose

// constexpr uint32_t PhysicsScene_SyncRaycastMultiple = 430713883; // symbol: physics::SyncRaycastN

constexpr uint32_t PhysicsTraceResult_GetHitObject = 2394822845; // symbol: physics::GetClientData

constexpr uint32_t PlayerSystem_OnPlayerSpawned = 2050111212; // symbol: cp::PlayerSystem::OnPlayerMainObjectSpawned

constexpr uint32_t PointOfInterestMappin_SetPhase = 803085170; // symbol: game::mappins::PointOfInterestMappin::SetPhase

constexpr uint32_t QuestPhaseInstance_ExecuteNode = 3227858325; // symbol: quest::PhaseInstance::ProcessNode
constexpr uint32_t QuestPhaseInstance_Initialize = 3423879019; // symbol: quest::PhaseInstance::OnCreate

constexpr uint32_t QuestRootInstance_Start = 797843833; // symbol: quest::RootInstance::Run

constexpr uint32_t QuestsSystem_CreateContext = 3144298192;
constexpr uint32_t QuestsSystem_OnGameRestored = 2048921710; // symbol: quest::QuestsSystem::OnGameRestored

constexpr uint32_t Render_Instance = 1931610229; // symbol: GRender

constexpr uint32_t RenderProxy_SetHighlightParams = 1093803822; // symbol: RenderProxyHandle::SetVisionModeHighlight
constexpr uint32_t RenderProxy_UpdateVisibility = 2124419179; // symbol: RenderProxyHandle::UpdateVisibility

constexpr uint32_t ResourceBank_ForgetResource = 2288918343; // symbol: res::ResourceBank::UnregisterResource

constexpr uint32_t ResourceDepot_CheckResource = 43194193; // symbol: res::ResourceGameDepot::ResourceExists
// constexpr uint32_t ResourceDepot_DestructArchive = 1988169744; // symbol: res::ResourceGameDepot::ArchiveInfo::~ArchiveInfo
constexpr uint32_t ResourceDepot_DestructArchives = 3517657864; // symbol: red::policies::NonTrivialDestructorExecutor<res::ResourceGameDepot::ArchiveInfo>::Execute
constexpr uint32_t ResourceDepot_InitializeArchives = 2892763485; // symbol: res::ResourceGameDepot::OpenArchiveSets
constexpr uint32_t ResourceDepot_LoadArchives = 3573367139;
constexpr uint32_t ResourceDepot_RequestResource = 2450934495; // symbol: res::ResourceGameDepot::CreateResourceAsyncSource

constexpr uint32_t ResourceLoader_RequestResource = 2365013187; // symbol: res::ResourceLoader::IssueLoadingRequest

constexpr uint32_t ResourcePath_Create = 3998356057; // symbol: res::ResourcePath::Build

constexpr uint32_t ResourceReference_EnsureLoaded = 2017464375; // symbol: res::ResourceReference::EnsureLoaded

constexpr uint32_t RuntimeEntityRegistry_RegisterEntity = 2840271332; // symbol: world::RuntimeEntityRegistry::RegisterEntity
constexpr uint32_t RuntimeEntityRegistry_UnregisterEntity = 3878623943; // symbol: world::RuntimeEntityRegistry::UnregisterEntity

constexpr uint32_t RuntimeSystemEntity_DetachEntity = 1737563910; // symbol: world::RuntimeSystemEntity::ScheduleEntityDetach

constexpr uint32_t EntityScene_ScheduleEntityAction = 3800374702; // symbol: ent::Scene::ScheduleEntityAction

constexpr uint32_t RuntimeSystemWeather_GetWeatherStateByIndex = 3215794229; // symbol: world::RuntimeSystemWeather::GetWeatherState
constexpr uint32_t RuntimeSystemWeather_SetWeatherByIndex = 2987664085; // symbol: world::RuntimeSystemWeather::SetWeatherState
constexpr uint32_t RuntimeSystemWeather_SetWeatherByName = 2334794340; // symbol: world::RuntimeSystemWeather::SetWeatherState

constexpr uint32_t RuntimeSystemWorldStreaming_LoadWorldJob = 2872059340;

constexpr uint32_t SerializableMap_Instance = 2558660817; // symbol: GSerializableMap
// constexpr uint32_t SerializableMap_CollectSerializables = 2056396508;

constexpr uint32_t ScriptBinder_CreateBitfield = 487007291; // symbol: CScriptDataBinder::CreateBitfield
constexpr uint32_t ScriptBinder_CreateClass = 1040327137; // symbol: CScriptDataBinder::CreateClass
constexpr uint32_t ScriptBinder_CreateEnum = 4171309343; // symbol: CScriptDataBinder::CreateEnum
constexpr uint32_t ScriptBinder_CreateFunction = 777921665; // symbol: CScriptDataBinder::CreateFunction
constexpr uint32_t ScriptBinder_CreateProperties = 3630769678; // symbol: CScriptDataBinder::CreateClassProperties
constexpr uint32_t ScriptBinder_ResolveNatives = 2952800760; // symbol: CScriptDataBinder::ResolveImports
constexpr uint32_t ScriptBinder_ResolveTypes = 1666326197; // symbol: CScriptDataBinder::ResolveTypeRefs
constexpr uint32_t ScriptBinder_TranslateBytecode = 465573805; // symbol: CScriptDataBinder::LoadOpcodes

constexpr uint32_t ScriptBundle_Collect = 1354309996; // symbol: CScriptedDataEnvironment::GetAllObjects
constexpr uint32_t ScriptBundle_ctor = 3991604425; // symbol: CScriptedDataEnvironment::CScriptedDataEnvironment
constexpr uint32_t ScriptBundle_dtor = 3993832650; // symbol: CScriptedDataEnvironment::~CScriptedDataEnvironment
constexpr uint32_t ScriptBundle_Read = 3761639893; // symbol: CScriptedDataEnvironment::Load

constexpr uint32_t ScriptOpCodes_Handlers = 961751128; // symbol: CScriptNativeFunctionMap::s_nativeGlobals
constexpr uint32_t ScriptOpCodes_Handlers_Cast = 2439126103; // symbol: OpDynamicCast
constexpr uint32_t ScriptOpCodes_Handlers_New = 2669615409; // symbol: OpNew
constexpr uint32_t ScriptOpCodes_Register = 2070546748; // symbol: ExportCoreOpcodes

constexpr uint32_t ScriptValidator_CompareType = 4224523662;
constexpr uint32_t ScriptValidator_Validate = 898639042; // symbol: CScriptDataValidator::Validate
constexpr uint32_t ScriptValidator_ValidateProperty = 560604283; // symbol: CScriptDataValidator::ValidatePropertyType

constexpr uint32_t SoundBankManager_ReadSoundBanksJson = 3961524856; // symbol: audio::SoundBankManager::LoadSoundBankData

constexpr uint32_t StatsDataSystem_CheckStatFlag = 2954893634; // symbol: game::StatsDataSystem::HasFlag
constexpr uint32_t StatsDataSystem_GetStatFlags = 3123320294; // symbol: game::StatsDataSystem::GetStatFlags
constexpr uint32_t StatsDataSystem_GetStatRange = 1444748215; // symbol: game::StatsDataSystem::GetStatLimits
constexpr uint32_t StatsDataSystem_InitializeParams = 3652194890; // symbol: game::StatsDataSystem::PrepareStatsLimits
constexpr uint32_t StatsDataSystem_InitializeRecords = 1299190886; // symbol: game::StatsDataSystem::PrepareStatTypeRecordIDs

// constexpr uint32_t StreamingSector_dtor = 3420392384; // symbol: world::StreamingSector::~StreamingSector
constexpr uint32_t StreamingSector_OnReady = 3972601611; // symbol: world::StreamingSector::OnPostLoad
constexpr uint32_t StreamingSector_PostLoad = 3972601611; // symbol: world::StreamingSector::OnPostLoad

constexpr uint32_t StreamingSystem_CollectNodeParallel = 288107567; // symbol: world::StreamingProxyQuery::CollectSingleParallelFor

constexpr uint32_t StreamingWorld_Serialize = 410718963; // symbol: world::StreamingWorld::OnSerialize

constexpr uint32_t TagSystem_AssignTag = 1239092911; // symbol: red::TagSystem::Register
constexpr uint32_t TagSystem_UnassignTag = 1875775378; // symbol: red::TagSystem::Unregister

constexpr uint32_t TransactionSystem_IsSlotSpawningAnyItem = 3317243811; // symbol: game::TransactionSystem::IsSlotSpawningAnyItem

constexpr uint32_t TPPRepresentationComponent_OnAttach = 4129169021; // symbol: game::TPPRepresentationComponent::OnAttach
constexpr uint32_t TPPRepresentationComponent_OnItemEquipped = 4010810747; // symbol: game::TPPRepresentationComponent::OnItemEquippedVisual
constexpr uint32_t TPPRepresentationComponent_OnItemUnequipped = 1933319146; // symbol: game::TPPRepresentationComponent::OnItemUnequipped

constexpr uint32_t TweakDB_CreateRecord = 838931066; // symbol: game::data::AddRecord
constexpr uint32_t TweakDB_Init = 4053739225;
constexpr uint32_t TweakDB_Load = 63182599; // symbol: game::data::TweakDB::LoadOptimized
constexpr uint32_t TweakDB_TryLoad = 464332086; // symbol: game::data::TweakDBLoader::LoadMainBlob
constexpr uint32_t TweakDBID_Derive = 4128708098;

constexpr uint32_t VehicleController_ToggleAuxLights = 1883248814;
constexpr uint32_t VehicleGarageComponent_LoadSummonSetup = 1159928678; // symbol: ResolveRttiType<THandle<game::device::Clearance>>
constexpr uint32_t VehicleSystem_ToggleGarageVehicle = 3027836941; // symbol: game::VehicleSystem::TogglePlayerVehicleInGarage

constexpr uint32_t VisionModeSystem_SetBraindanceMode = 1070077985; // symbol: game::VisionModeSystem::SetFocusModeType

constexpr uint32_t VisualController_LoadDependencies = 2912168594; // symbol: ent::VisualControllerComponent::Token::ScheduleDependencyStreamingJobs

constexpr uint32_t WorkspotSystem_GetWorkspotInstance = 2868321598; // symbol: work::WorkspotSystem::FindInstance

// constexpr uint32_t WorldNodeInstance_Attach = 3515291207; // symbol: world::INodeInstance::PerformAttach
// constexpr uint32_t WorldNodeInstance_Detach = 3473806907; // symbol: world::INodeInstance::PerformDetach
constexpr uint32_t WorldNodeInstance_Initialize = 624308217; // symbol: world::INodeInstance::PerformInitialization
constexpr uint32_t WorldNodeInstance_SetVisibility = 2290487415; // symbol: world::INodeInstance::SetVisibility

constexpr uint32_t RawFileReader_Create = 3990695694; // symbol: fs::RawFileReader::Create
constexpr uint32_t BaseImageLoader_Load = 4201327110; // symbol: img::BaseImageLoader::Load
constexpr uint32_t DynamicTexture_RecreateRenderResource = 1003164736; // symbol: DynamicTexture::RecreateRenderResource_NoLock

constexpr uint32_t CBitmapTexture_CreateRenderResource = 2299990195; // symbol: CBitmapTexture::CreateRenderResource

constexpr uint32_t BinaryLoaderAsyncContext_BuildDeserializationJobChain = 2615093182; // symbol: serialization::helper::BuildDeserializationJobChain
constexpr uint32_t BinaryLoaderAsyncContext_ExecutePostLoad = 3892979844;
constexpr uint32_t BinaryLoaderAsyncContext_LoadFileTableHeader = 3216121256; // symbol: serialization::helper::LoadFileTableHeader
constexpr uint32_t BinaryLoaderAsyncContext_LoadObjectData = 780082120; // symbol: serialization::helper::LoadObjectData
constexpr uint32_t BinaryLoaderAsyncContext_NotifyFinished = 1147149338; // symbol: serialization::helper::NotifyFinished
constexpr uint32_t BinaryLoaderAsyncContext_OnObjectDataLoaded = 461646070; // symbol: serialization::helper::OnObjectDataLoaded
constexpr uint32_t BinaryLoaderAsyncContext_WaitForPostLoadJob = 3535021644; // job: Serialization/WaitForEditorPostLoadJobs
constexpr uint32_t BinaryLoaderAsyncContext_ctor = 1877546326; // symbol: serialization::helper::BinaryLoaderAsyncContext::BinaryLoaderAsyncContext
constexpr uint32_t BinaryLoaderAsyncContext_dtor = 1881150807; // symbol: serialization::helper::BinaryLoaderAsyncContext::~BinaryLoaderAsyncContext

constexpr uint32_t BinaryLoader_LoadAsyncWithCallback = 2577814646; // symbol: serialization::BinaryLoader::LoadAsyncWithCallback
constexpr uint32_t BinaryLoader_LoadFromMemory = 1175004170; // symbol: serialization::BinaryLoader::LoadFromMemory

constexpr uint32_t BinarySaver_SetupExports = 1580605974; // symbol: serialization::BinarySaver::SetupExports
constexpr uint32_t BinarySaver_ProcessBuffer = 3258331205; // symbol: serialization::ProcessBuffer_NoLock

constexpr uint32_t ProcessedBufferInfo_ResultBufferPtr_dtor = 2618237684;

constexpr uint32_t DeferredDataBufferType_Serialize = 274538689; // symbol: serialization::DeferredDataBufferType::Serialize

constexpr uint32_t DeferredDataBuffer_LoadContentDirect = 2358255561; // symbol: serialization::DeferredDataBuffer::Editor_LoadContentDirect
constexpr uint32_t DeferredDataBuffer_SetContentDirect = 3873121680; // symbol: serialization::DeferredDataBuffer::Convert_SetContentDirect
constexpr uint32_t DeferredDataBuffer_Serialize = 4145354443; // symbol: serialization::DeferredDataBuffer::Serialize

constexpr uint32_t FileTablesBuilder_MapString = 2006784339; // symbol: serialization::FileTablesBuilder::MapString
constexpr uint32_t FileTablesBuilder_ctor = 3310165295; // symbol: serialization::FileTablesBuilder::FileTablesBuilder

constexpr uint32_t FileTables_Save = 4134867523; // symbol: serialization::FileTables::Save

constexpr uint32_t RuntimeTables_LoadExports = 2901686778; // symbol: serialization::RuntimeTables::LoadExports

constexpr uint32_t StructureMapper_MapBuffer = 4292550062; // symbol: serialization::StructureMapper::MapBuffer
constexpr uint32_t StructureMapper_MapName = 2633307465; // symbol: serialization::StructureMapper::MapName
constexpr uint32_t StructureMapper_MapObjects = 3013351939; // symbol: serialization::StructureMapper::MapObjects
constexpr uint32_t StructureMapper_MapPointer = 2068061927; // symbol: serialization::StructureMapper::MapPointer
constexpr uint32_t StructureMapper_MapResourceDeferredReference = 1505960539; // symbol: serialization::StructureMapper::MapResourceDeferredReference
constexpr uint32_t StructureMapper_MapResourceReference = 1221664570; // symbol: serialization::StructureMapper::MapResourceReference
constexpr uint32_t StructureMapper_MapType = 1639716971; // symbol: serialization::StructureMapper::MapType
constexpr uint32_t StructureMapper_dtor = 1173360434; // symbol: serialization::StructureMapper::~StructureMapper

constexpr uint32_t AsyncIO_Instance = 2124810438; // symbol: GAsyncIO
constexpr uint32_t AsyncIO_GetFileSize = 3535014798; // symbol: io::AsyncIO::GetFileSize
constexpr uint32_t AsyncIO_BeginRead = 1869289614; // symbol: io::AsyncIO::BeginRead
constexpr uint32_t AsyncIO_FinishAsyncRead = 1167012136;
constexpr uint32_t AsyncIO_ReadFileInline = 2239638506; // symbol: serialization::helper::ReadFileInline
constexpr uint32_t AsyncIO_OpenSystemHandle = 582815077; // symbol: io::win32::SystemFile::Open

constexpr uint32_t PackageBuilder_AppendPackage = 1080759159; // symbol: red::PackageBuilder::AppendPackage
constexpr uint32_t PackageBuilder_BuildPackage = 1573789409; // symbol: red::PackageBuilder::BuildPackage
constexpr uint32_t PackageBuilder_Initialize = 1944983789; // symbol: red::PackageBuilder::Initialize
constexpr uint32_t PackageBuilder_OverrideObject = 1120868308; // symbol: red::PackageBuilder::OverrideObject
constexpr uint32_t PackageBuilder_ReadObject = 2048660705; // symbol: red::PackageBuilder::ReadObject
constexpr uint32_t PackageBuilder_WriteObjectWithDefault = 3705083463; // symbol: red::PackageBuilder::WriteObject
constexpr uint32_t PackageBuilder_ctor = 2676296231; // symbol: red::PackageBuilder::PackageBuilder
constexpr uint32_t PackageBuilder_dtor = 2678131240; // symbol: red::PackageBuilder::~PackageBuilder
constexpr uint32_t PackageLayoutSaver_WriteLayout = 1754602396; // symbol: red::PackageLayoutSaver::WriteLayout

constexpr uint32_t Compression_EnsureOodleInit = 3671003851; // symbol: compression::kraken::helper::EnsureOodleInit

constexpr uint32_t AsyncSourceBufferAsyncProxy_VFT = 1993741748; // symbol: serialization::helper::AsyncSourceBufferAsyncProxy$VFT

constexpr uint32_t MemoryFileBufferAsyncProxy_VFT = 1574769982; // symbol: serialization::helper::MemoryFileBufferAsyncProxy$VFT
constexpr uint32_t MemoryFileBufferAsyncProxy_LoadData = 1045964686; // symbol: serialization::helper::MemoryFileBufferAsyncProxy::LoadData
}

// clang-format on
