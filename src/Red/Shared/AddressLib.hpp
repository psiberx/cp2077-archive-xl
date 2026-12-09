#pragma once

// clang-format off

namespace Red::AddressLib
{
constexpr uint32_t Main = 240386859; // wWinMain

constexpr uint32_t ExecuteProcess = 2203918127; // CProcessRunner::Run
constexpr uint32_t InvokeSCC = 2746819158;
constexpr uint32_t LogChannel = 3083410640; // funcLogChannel
constexpr uint32_t UnpackFloat = 88935777; // Float16Compressor::Decompress
constexpr uint32_t GetScriptGameInstance = 1559305924; // funcGetGameInstance

constexpr uint32_t AISpotPersistentDataArray_Reserve = 3842971216; // red::DynArray<AI::SpotPersistentData>::ResizeBuffer
constexpr uint32_t AIWorkspotManager_RegisterSpots = 2515346652; // AI::WorkspotManager::RegisterSpotsPersistentData

constexpr uint32_t AnimatedComponent_InitializeAnimations = 2855474741; // ent::AnimatedComponent::RecreateFinalAnimationSetup

constexpr uint32_t AppearanceChanger_ComputePlayerGarment = 3243419919;
constexpr uint32_t AppearanceChanger_GetBaseMeshOffset = 4219677283; // garment::GetGarmentSortingIndex
constexpr uint32_t AppearanceChanger_GetSuffixes = 63057648;
constexpr uint32_t AppearanceChanger_GetSuffixValue = 3294244838;
constexpr uint32_t AppearanceChanger_RegisterPart = 3169139695; // ent::Assembler::AddAppearancePart
constexpr uint32_t AppearanceChanger_SelectAppearanceName = 2770550105; // game::ItemFactoryUtils::PickAppearanceFromVisualTags

constexpr uint32_t AppearanceChangeSystem_ChangeAppearance1 = 735526026; // world::RuntimeSystemEntityAppearanceChanger::ScheduleAppearanceChange
constexpr uint32_t AppearanceChangeSystem_ChangeAppearance2 = 386815609; // world::RuntimeSystemEntityAppearanceChanger::ScheduleSynchronizedAppearanceChanges

constexpr uint32_t AppearanceDefinition_ExtractPartComponents = 39206067; // appearance::InstantiateComponents

constexpr uint32_t AppearanceNameVisualTagsPreset_GetVisualTags = 1186798404; // game::VisualTagHelper::GetCachedVisualTags

constexpr uint32_t AppearanceResource_FindAppearanceDefinition = 549398675; // appearance::AppearanceResource::GetAppearance
constexpr uint32_t AppearanceResource_PostLoad = 3141736993; // appearance::AppearanceResource::OnPostLoad

constexpr uint32_t AsyncFileAPI_CloseAndFreeSystemHandle = 3883147390; // red::memory::internal::DeleteHelper<io::win32::SystemFile>
constexpr uint32_t AsyncFileAPI_Instance = 2124810438; // GAsyncIO
constexpr uint32_t AsyncFileAPI_OpenSystemHandle = 582815077; // io::win32::SystemFile::Open

constexpr uint32_t AttachmentSlots_InitializeSlots = 3224838039; // game::AttachmentSlots::InitializeSlots
constexpr uint32_t AttachmentSlots_IsSlotEmpty = 4231927464; // game::AttachmentSlots::SI_IsSlotEmpty
constexpr uint32_t AttachmentSlots_IsSlotSpawning = 1283201918; // game::AttachmentSlots::SI_IsSlotEmptySpawningItem

constexpr uint32_t BufferReader_MakeType0 = 1299073554; // serialization::IBufferAsyncProxy::CreateFromAsyncSource
constexpr uint32_t BufferReader_MakeType1 = 3578095989; // red::CreateUniquePtr<serialization::helper::MemoryFileBufferAsyncProxy, serialization::MemoryFileBufferAsyncProxySetup>

constexpr uint32_t Camera_ProjectPoint = 1517361120; // CRenderCamera::ProjectWorldToScreen

constexpr uint32_t CBaseEngine_InitEngine = 3273923080; // CBaseEngine::OnRootSystemInitialization
constexpr uint32_t CBaseEngine_InvokeSCC = 2746819158;
constexpr uint32_t CBaseEngine_LoadGatheredResources = 3729789488; // CBaseEngine::LoadEngineGatheredResources
constexpr uint32_t CBaseEngine_LoadScripts = 3570081113; // CBaseEngine::LoadScripts
constexpr uint32_t CBaseEngine_MainLoopTick = 1875906465; // CBaseEngine::ProcessMainLoopFrame
constexpr uint32_t CBaseEngine_Shutdown = 2857110166; // CBaseEngine::Shutdown

constexpr uint32_t CBaseFunction_InternalExecute = 2744524784; // rtti::Function::InternalCallNative

constexpr uint32_t CBaseStack_ResolveContext = 1745688837; // rtti::FunctionContext::GetScriptableContext

constexpr uint32_t CGameFramework_InitializeGameInstance = 4007601841;

constexpr uint32_t CharacterCustomizationFeetController_OnSlotUpdated = 2438273506; // game::ui::CharacterCustomizationFeetController::OnSlotUpdated

constexpr uint32_t CharacterCustomizationGenitalsController_CheckState = 2347184335; // game::ui::CharacterCustomizationGenitalsController::IsBodyCovered
constexpr uint32_t CharacterCustomizationGenitalsController_OnAttach = 1782982010; // game::ui::CharacterCustomizationGenitalsController::OnAttach

constexpr uint32_t CharacterCustomizationHairstyleController_CheckState = 2652844338;
constexpr uint32_t CharacterCustomizationHairstyleController_OnDetach = 2249860539; // game::ui::CharacterCustomizationHeadPartsController::OnDetach

constexpr uint32_t CharacterCustomizationHelper_GetHairColor = 3414699684; // game::ItemFactoryUtils::ResolveHairColorAppearanceName

constexpr uint32_t CharacterCustomizationState_GetArmsAppearances1 = 110771572; // game::ui::CharacterCustomizationState::GetArmsCustomization
constexpr uint32_t CharacterCustomizationState_GetArmsAppearances2 = 4059182261; // game::ui::CharacterCustomizationState::GetArmsCustomization
constexpr uint32_t CharacterCustomizationState_GetBodyAppearances1 = 4014159024; // game::ui::CharacterCustomizationState::GetBodyCustomization
constexpr uint32_t CharacterCustomizationState_GetBodyAppearances2 = 56573295; // game::ui::CharacterCustomizationState::GetBodyCustomization
constexpr uint32_t CharacterCustomizationState_GetHeadAppearances1 = 4051123539; // game::ui::CharacterCustomizationState::GetHeadCustomization
constexpr uint32_t CharacterCustomizationState_GetHeadAppearances2 = 3766105236; // game::ui::CharacterCustomizationState::GetHeadCustomization

constexpr uint32_t CharacterCustomizationSystem_GetResource = 4275058446; // game::ui::CharacterCustomizationSystem::GetCharacterCustomizationInfoResource
constexpr uint32_t CharacterCustomizationSystem_Initialize = 2343126786; // game::ui::CharacterCustomizationSystem::SetCustomizationOptionsResource
constexpr uint32_t CharacterCustomizationSystem_InitializeAppOption = 1092645213;
constexpr uint32_t CharacterCustomizationSystem_InitializeMorphOption = 3776734053;
constexpr uint32_t CharacterCustomizationSystem_InitializeSwitcherOption = 2229107513;
constexpr uint32_t CharacterCustomizationSystem_Uninitialize = 402202441; // game::ui::CharacterCustomizationSystem::ResetCustomizationOptionsResource

constexpr uint32_t CMesh_AddStubAppearance = 555290091; // CMesh::CreateDefaultAppearance
constexpr uint32_t CMesh_FindAppearance = 3007126651; // CMesh::GetAppearanceInternal
constexpr uint32_t CMesh_GetAppearance = 773462733; // CMesh::GetAppearanceSafe
constexpr uint32_t CMesh_LoadMaterialsAsync = 479081020;
constexpr uint32_t CMesh_PostLoad = 2272530537; // CMesh::OnPostLoad
constexpr uint32_t CMesh_ShouldPreloadAppearances = 503977943; // CMesh::IsRenderMaterialSetupForAllAppearancesPreloaded

constexpr uint32_t CommunitySystem_Update = 1559565515; // game::CommunitySystem::ProcessPendingRequests

constexpr uint32_t EngineConfig_GetInstance = 3182170505; // Config::GetConfigSystem

constexpr uint32_t EngineConfigStore_GetVar = 3758823966; // Config::CConfigVarRegistry::Find

constexpr uint32_t EngineTime_Frequency = 3151104823; // EngineTime::s_timerFreqDbl

constexpr uint32_t Entity_Assemble = 2182550867; // ent::Entity::Assemble
constexpr uint32_t Entity_Attach = 4248638169; // ent::Entity::Attach
constexpr uint32_t Entity_Detach = 2263681375; // ent::Entity::Detach
constexpr uint32_t Entity_Dispose = 2515274237; // ent::Entity::Dispose
constexpr uint32_t Entity_Initialize = 3490519617; // ent::Entity::Initialize
constexpr uint32_t Entity_Reassemble = 1560690857;
constexpr uint32_t Entity_RequestComponents = 2296260874; // ent::Entity::RequestComponents
constexpr uint32_t Entity_ResolveRecordID = 525805301; // game::PuppetBase::FindCharacterRecordID
constexpr uint32_t Entity_Uninitialize = 3596356635; // ent::Entity::Uninitialize

constexpr uint32_t EntityBuilder_ComponentsExtractionJob = 489494088;
constexpr uint32_t EntityBuilder_ScheduleComponentsExtraction = 286399256; // ent::EntityBuilder::ScheduleComponentsExtraction

constexpr uint32_t EntityID_ToStringDEBUG = 3457552837; // ent::EntityID::ToDebugString

constexpr uint32_t EntitySpawner_SpawnEntity = 3068279668; // ent::EntitySpawnService::SpawnEntity
constexpr uint32_t EntitySpawner_SpawnFromTemplate = 2509382878; // spawn::Set::SpawnObject

constexpr uint32_t EntitySpawnerToken_dtor = 552341017; // ent::EntitySpawnServiceToken::~EntitySpawnServiceToken

constexpr uint32_t EntityTemplate_FindAppearance = 36838056; // ent::EntityTemplate::GetAppearance
constexpr uint32_t EntityTemplate_OnLoad = 2741376473; // ent::EntityTemplate::OnPostLoad

constexpr uint32_t ExtensionLoader_AddConfig = 3288537620; // gamemod::ExtensionLoader::AddConfig
constexpr uint32_t ExtensionLoader_Configure = 1778061298; // gamemod::ExtensionLoader::Configure

constexpr uint32_t ExtensionService_Bootstrap = 2729382209; // gamemod::ExtensionService::OnBootstrap
constexpr uint32_t ExtensionService_Shutdown = 2436305119; // gamemod::ExtensionService::OnShutdown

constexpr uint32_t FactoryIndex_LoadFactoryAsync = 1931943018; // ent::GenericListFactory::ParseFile
constexpr uint32_t FactoryIndex_ResolveFactory = 3139705165; // ent::GenericListFactory::LookupNameInternal

constexpr uint32_t FileSystem_Close = 633872857; // red::UniquePtr<ink::ICameraDescriptor, red::memory::DefaultUniquePtrDestructor>::~UniquePtr<ink::ICameraDescriptor, red::memory::DefaultUniquePtrDestructor>
constexpr uint32_t FileSystem_Instance = 3788966949; // GFileManager

constexpr uint32_t GameApplication_InitResourceDepot = 2923109755; // app::AppInstance::Initialize_ResourceDepot

constexpr uint32_t GarmentAssembler_ExtractComponentsJob = 3273676055;
constexpr uint32_t GarmentAssembler_FindState = 2594581880; // game::GarmentItemAggregator::GetOwnerAppearanceDataForEditing
constexpr uint32_t GarmentAssembler_OnGameDetach = 709304039; // game::ItemFactorySystemLowLevel::WorldPendingDetach
constexpr uint32_t GarmentAssembler_ProcessGarment = 3456328523; // garment::GarmentLoadingToken::Internal_LoadGarment
constexpr uint32_t GarmentAssembler_ProcessMorphedMesh = 1567972572; // garment::GarmentLoadingToken::Internal_SetLoadedMesh
constexpr uint32_t GarmentAssembler_ProcessSkinnedMesh = 1663588463; // garment::GarmentLoadingToken::Internal_SetLoadedMesh
constexpr uint32_t GarmentAssembler_RemoveItem = 1863723270; // game::GarmentItemAggregator::RemoveItemFromOwner

constexpr uint32_t GarmentAssemblerState_AddParts = 1925458827; // game::GarmentItemAggregator::OwnerAppearanceData::AddParts
constexpr uint32_t GarmentAssemblerState_AddPartsOverride = 3588501123; // game::GarmentItemAggregator::OwnerAppearanceData::AddPartsOverride
constexpr uint32_t GarmentAssemblerState_AddPartsCustomOverride = 3171300420; // game::GarmentItemAggregator::OwnerAppearanceData::AddPartsCustomOverride
constexpr uint32_t GarmentAssemblerState_RemoveParts = 3996719784; // game::GarmentItemAggregator::OwnerAppearanceData::RemoveParts
constexpr uint32_t GarmentAssemblerState_RemovePartsOverride = 3850509800; // game::GarmentItemAggregator::OwnerAppearanceData::RemovePartsOverride

constexpr uint32_t IComponent_Toggle = 3370191745; // ent::IComponent::Enable

constexpr uint32_t IMaterial_GetRenderData = 3016235445; // IMaterial::GetRenderResource

constexpr uint32_t ImpostorComponent_OnAttach = 4002093843; // game::ImpostorComponent::OnAttach

constexpr uint32_t InkDrawArea_GetBoundingRect = 446829303; // ink::DrawArea::GetBoundaryRect

constexpr uint32_t InkImageWidget_SetDynamicAtlas = 1385437203; // ink::ImageWidget::SetAtlas
constexpr uint32_t InkImageWidget_SetDynamicTexture = 736107298; // ink::ImageWidget::SetDynamicTexture

constexpr uint32_t InkTextureAtlas_AddPart = 23859798; // ink::TextureAtlas::AddPart
constexpr uint32_t InkTextureAtlas_CreateFromDynamicTexture = 2942120228; // CreateHandle<ink::TextureAtlas, THandle<DynamicTexture>>

constexpr uint32_t InkLayer_AttachLibraryInstance = 2019635589; // ink::Layer::SetupSpawnedWidgetLibrary
constexpr uint32_t InkLayer_AttachWidgetTree = 2050958960; // ink::Layer::SetupWidgetLogicControllers
constexpr uint32_t InkLayer_RegisterListener = 4792499; // ink::Layer::ScheduleRegisterEventBrokerListener

constexpr uint32_t InkLogicController_OnArrangeChildrenComplete = 3589084925; // ink::WidgetLogicController::OnArrangeChildrenComplete
constexpr uint32_t InkLogicController_OnInitialize = 2671382832; // ink::WidgetLogicController::Initialize
constexpr uint32_t InkLogicController_OnUninitialize = 1159862457; // ink::FastTravelLoadingScreenLogicController::Uninitialize

constexpr uint32_t inkPointerHandler_Create = 630009171; // red::CreateSharedPtr<ink::HittestGrid>
constexpr uint32_t inkPointerHandler_Override = 4279316794; // ink::HittestGrid::InsertCustomHitTester
constexpr uint32_t inkPointerHandler_Reset = 3695579637; // ink::HittestGrid::ClearGrid

constexpr uint32_t InkSpawner_ControllerInjectionEnabled = 2890273101;
constexpr uint32_t InkSpawner_FinishAsyncSpawn = 4097515464;

constexpr uint32_t InkSystem_Instance = 2635337807;
constexpr uint32_t InkSystem_ProcessCharacterEvent = 4284882427; // ink::InkSystem::ProcessVisibleCharacterEvent
constexpr uint32_t InkSystem_ProcessInputEvents = 673454961; // ink::InkSystem::ProcessInput

constexpr uint32_t InkWidget_Draw = 1737035665; // ink::Widget::Draw
constexpr uint32_t InkWidget_GetLayer = 1667176558; // ink::Widget::GetLayerInterface
constexpr uint32_t InkWidget_IsVisible = 3227716428; // ink::Widget::GetVisible
constexpr uint32_t InkWidget_ScriptAddChild = 3558023194; // ink::CompoundWidget::funcAddChildByType
constexpr uint32_t InkWidget_ScriptReparent = 492509908; // ink::Widget::funcReparent
constexpr uint32_t InkWidget_SetLayer = 2516523266; // ink::Widget::SetLayerInterface
constexpr uint32_t InkWidget_SpawnFromLibrary = 111687851; // ink::SpawnChildFromLibrary
constexpr uint32_t InkWidget_TriggerEvent = 3357288308; // ink::EventsManager::CallEvent<THandle<ink::PointerEvent>>

constexpr uint32_t InkWidgetContext_AddWidget = 2526158623; // ink::RecordHittestGeometry
constexpr uint32_t InkWidgetContext_Clone = 3823045541; // ink::DrawArguments::DrawArguments

constexpr uint32_t InkWidgetLibrary_AsyncSpawnFromExternal = 3860807819;
constexpr uint32_t InkWidgetLibrary_AsyncSpawnFromLocal = 2342073570;
constexpr uint32_t InkWidgetLibrary_FindExternalLibrary = 2756653218; // ink::WidgetLibraryResource::FindExternalWidgetLibraryResource
constexpr uint32_t InkWidgetLibrary_SpawnFromExternal = 506278179; // ink::WidgetLibraryResource::SpawnExternalLibraryItem
constexpr uint32_t InkWidgetLibrary_SpawnFromLocal = 1158555307; // ink::WidgetLibraryResource::SpawnLibraryItem

constexpr uint32_t InkWindow_ctor = 1410271027; // ink::Window::Window
constexpr uint32_t InkWindow_dtor = 1413416760; // ink::Window::~Window
constexpr uint32_t InkWindow_IsPointerVisible = 2091454561; // ink::VirtualWindow::IsCursorVisible
constexpr uint32_t InkWindow_SetPointerVisibility = 3741389418; // ink::VirtualWindow::SetCursorVisibility
constexpr uint32_t InkWindow_SetPointerWidget = 621352754; // ink::VirtualWindow::SetCursor
constexpr uint32_t InkWindow_TogglePointerInput = 1797656531; // ink::Window::SetWindowInteractive

constexpr uint32_t InkWorldLayer_UpdateComponents = 2254060789;

constexpr uint32_t IPlacedComponent_SetTransform = 1828854026; // ent::IPlacedComponent::SetLocalTransform

constexpr uint32_t IScriptable_CheckClass = 2487884020; // IScriptable::funcIsA
constexpr uint32_t IScriptable_CheckExactClass = 1797004238; // IScriptable::funcIsExactlyA

constexpr uint32_t ISerializable_Clone = 2601784524; // tools::CloneObject

constexpr uint32_t ItemFactoryAppearanceChangeRequest_LoadAppearance = 3392610574; // game::GarmentItemFactoryAppearanceChangeRequest::DoStartLoadAppearanceResource
constexpr uint32_t ItemFactoryAppearanceChangeRequest_LoadTemplate = 1291460507; // game::GarmentItemFactoryAppearanceChangeRequest::DoStartLoadEntityResource

constexpr uint32_t ItemFactoryRequest_LoadAppearance = 3659799256; // game::GarmentItemFactoryRequest::DoStartLoadAppearanceResource

constexpr uint32_t JobHandle_Wait = 1576079097; // job::FlushCounter
constexpr uint32_t JobCompletionDeferral_TryFinish = 4221178598; // job::CompletionDeferral::TryFinishDeferral

constexpr uint32_t JournalManager_LoadJournal = 1964512489; // game::JournalManager::LoadTreeAsync
constexpr uint32_t JournalManager_TrackQuest = 3274382593; // game::JournalManager::TrackQuestEntry

constexpr uint32_t JournalRootFolderEntry_Initialize = 1945256833; // game::JournalRootFolderEntry::Initialize

constexpr uint32_t JournalTree_ProcessJournalIndex = 2052144225; // game::JournalTree::LoadFromIndexResource

constexpr uint32_t Localization_LoadLipsyncs = 1488657506; // scn::SceneInstanceResources::LoadLipsyncMapping
constexpr uint32_t Localization_LoadOnScreens = 3550098299;
constexpr uint32_t Localization_LoadSubtitles = 772484645;
constexpr uint32_t Localization_LoadVoiceOvers = 4223669659;

constexpr uint32_t MappinSystem_GetMappinData = 3603701972;
constexpr uint32_t MappinSystem_GetPoiData = 2918455690;
constexpr uint32_t MappinSystem_OnStreamingWorldLoaded = 140387944; // game::mappins::MappinSystem::OnStreamingWorldLoaded

constexpr uint32_t MeshAppearance_LoadMaterialSetupAsync = 1419388740; // mesh::MeshAppearance::IssueLoadRenderMaterialSetup

constexpr uint32_t MeshMaterialBuffer_LoadMaterialAsync = 1609519068;

constexpr uint32_t MorphTargetManager_ApplyMorphTarget = 633871992; // ent::MorphTargetManagerComponent::SetTargetWeightWithNormalize

constexpr uint32_t MorphTargetMesh_PostLoad = 1523127443; // MorphTargetMesh::OnPostLoad

constexpr uint32_t NodeRef_Create = 3491172781; // world::NodeRef::Parse
constexpr uint32_t NodeRef_Resolve = 4243265158; // world::NodeRef::Resolve

constexpr uint32_t ObjectSerializer_Prepare = 1944983789; // red::PackageBuilder::Initialize
constexpr uint32_t ObjectSerializer_ReadFromStrean = 125247621; // save::LoadSerializable
constexpr uint32_t ObjectSerializer_WriteToBuffer = 2646156567;

constexpr uint32_t PersistencySystem_SetPersistentStateData = 546121377;

constexpr uint32_t PersistentObject_InitializeState = 3442350580; // game::IPersistentObject::InitPersistentState

constexpr uint32_t PhysicsGeometry_Destruct = 4084208396; // physics::PhysXGeometryWrapper::Deconstruct
constexpr uint32_t PhysicsGeometry_FixOrientation = 3480428029; // physics::PhysXGeometryWrapper::AdjustCapsuleOrientation
constexpr uint32_t PhysicsGeometry_GetBoundingBox = 1323310044; // physics::PhysXGeometryWrapper::CalcWorldBounds

constexpr uint32_t PhysicsProxy_GetActorPhysxPtr = 814094301; // physics::GetPxRigidActor
constexpr uint32_t PhysicsProxy_GetActorWorldTransform = 391385890; // physics::GetTransform
constexpr uint32_t PhysicsProxy_GetHitObject = 2394822845; // physics::GetClientData
constexpr uint32_t PhysicsProxy_GetNumActors = 1627852665; // physics::GetNumSubObjects
constexpr uint32_t PhysicsProxy_GetNumShapes = 472845746; // physics::GetNbShapes
constexpr uint32_t PhysicsProxy_GetShapeGeometry = 578361242; // physics::GetGeometry
constexpr uint32_t PhysicsProxy_GetShapeLocalTransform = 2380600610; // physics::GetShapeLocalPose

constexpr uint32_t PhysicsScene_SyncRaycastMultiple = 430713883; // physics::SyncRaycastN

constexpr uint32_t PhysicsTraceResult_GetHitObject = 2394822845; // physics::GetClientData

constexpr uint32_t PlayerSystem_OnPlayerSpawned = 2050111212; // cp::PlayerSystem::OnPlayerMainObjectSpawned

constexpr uint32_t PointOfInterestMappin_SetPhase = 803085170; // game::mappins::PointOfInterestMappin::SetPhase

constexpr uint32_t QuestLoader_PhasePreloadCheck = 1567104722; // quest::ResourceLoaderContext::IsPathSupposedToBeLoaded
constexpr uint32_t QuestLoader_ProcessPhaseResource = 790570700; // quest::QuestResourceLoader::OnLoaded

constexpr uint32_t QuestPhaseInstance_ExecuteGraph = 779107884; // quest::PhaseInstance::RunFromNode
constexpr uint32_t QuestPhaseInstance_ExecuteNode = 3227858325; // quest::PhaseInstance::ProcessNode
constexpr uint32_t QuestPhaseInstance_Initialize = 3423879019; // quest::PhaseInstance::OnCreate

constexpr uint32_t QuestRootInstance_Start = 797843833; // quest::RootInstance::Run

constexpr uint32_t QuestsSystem_CreateContext = 3144298192;
constexpr uint32_t QuestsSystem_OnGameRestored = 2048921710; // quest::QuestsSystem::OnGameRestored

constexpr uint32_t RenderData_Release = 2996308699; // IRenderObject::Release

constexpr uint32_t RenderDataPtr_Release = 2996308699; // IRenderObject::Release

constexpr uint32_t RenderProxy_SetHighlightParams = 1093803822; // RenderProxyHandle::SetVisionModeHighlight
constexpr uint32_t RenderProxy_SetMaterialOverride = 429336746; // RenderProxyHandle::SetMeshMaterialOverlay
constexpr uint32_t RenderProxy_SetScanningState = 2838044016; // RenderProxyHandle::SetVisionModeScanState
constexpr uint32_t RenderProxy_SetVisibility = 1790971865; // RenderProxyHandle::SetVisibility
constexpr uint32_t RenderProxy_UpdateVisibility = 2124419179; // RenderProxyHandle::UpdateVisibility

constexpr uint32_t ResourceBank_ForgetResource = 2288918343; // res::ResourceBank::UnregisterResource

constexpr uint32_t ResourceDepot_CheckResource = 43194193; // res::ResourceGameDepot::ResourceExists
constexpr uint32_t ResourceDepot_DestructArchive = 1988169744; // res::ResourceGameDepot::ArchiveInfo::~ArchiveInfo
constexpr uint32_t ResourceDepot_DestructArchives = 3517657864; // red::policies::NonTrivialDestructorExecutor<res::ResourceGameDepot::ArchiveInfo>::Execute
constexpr uint32_t ResourceDepot_InitializeArchives = 2892763485; // res::ResourceGameDepot::OpenArchiveSets
constexpr uint32_t ResourceDepot_LoadArchives = 3573367139;
constexpr uint32_t ResourceDepot_RequestResource = 2450934495; // res::ResourceGameDepot::CreateResourceAsyncSource

constexpr uint32_t ResourceLoader_OnUpdate = 3955625134; // res::ResourceLoader::Update
constexpr uint32_t ResourceLoader_RequestResource = 2365013187; // res::ResourceLoader::IssueLoadingRequest

constexpr uint32_t ResourcePath_Create = 3998356057; // res::ResourcePath::Build

constexpr uint32_t ResourceReference_EnsureLoaded = 2017464375; // res::ResourceReference::EnsureLoaded

constexpr uint32_t RuntimeEntityRegistry_RegisterEntity = 2840271332; // world::RuntimeEntityRegistry::RegisterEntity
constexpr uint32_t RuntimeEntityRegistry_UnregisterEntity = 3878623943; // world::RuntimeEntityRegistry::UnregisterEntity

constexpr uint32_t RuntimeSystemEntity_AttachEntity = 1576214475; // world::RuntimeSystemEntity::ScheduleEntityAttach
constexpr uint32_t RuntimeSystemEntity_DetachEntity = 2597397686; // world::RuntimeSystemEntity::ScheduleEntitySetLOD

constexpr uint32_t RuntimeSystemWeather_GetEnvironmentDefinition = 1471948702; // world::RuntimeSystemWeather::GetEnvironmentDefinition
constexpr uint32_t RuntimeSystemWeather_GetWeatherState = 2679119876; // world::RuntimeSystemWeather::GetWeatherState
constexpr uint32_t RuntimeSystemWeather_SetWeatherByIndex = 2987664085; // world::RuntimeSystemWeather::SetWeatherState
constexpr uint32_t RuntimeSystemWeather_SetWeatherByName = 2334794340; // world::RuntimeSystemWeather::SetWeatherState

constexpr uint32_t RuntimeSystemWorldStreaming_LoadWorldJob = 2872059340;

constexpr uint32_t SerializableMap_Instance = 2558660817; // GSerializableMap
constexpr uint32_t SerializableMap_CollectSerializables = 2056396508;

constexpr uint32_t ScriptBinder_CreateBitfield = 487007291; // CScriptDataBinder::CreateBitfield
constexpr uint32_t ScriptBinder_CreateClass = 1040327137; // CScriptDataBinder::CreateClass
constexpr uint32_t ScriptBinder_CreateEnum = 4171309343; // CScriptDataBinder::CreateEnum
constexpr uint32_t ScriptBinder_CreateFunction = 777921665; // CScriptDataBinder::CreateFunction
constexpr uint32_t ScriptBinder_CreateProperties = 3630769678; // CScriptDataBinder::CreateClassProperties
constexpr uint32_t ScriptBinder_ResolveNatives = 2952800760; // CScriptDataBinder::ResolveImports
constexpr uint32_t ScriptBinder_ResolveTypes = 1666326197; // CScriptDataBinder::ResolveTypeRefs
constexpr uint32_t ScriptBinder_TranslateBytecode = 3442875632; // CScriptDataBinder::LoadOpcodes

constexpr uint32_t ScriptBundle_Collect = 1354309996; // CScriptedDataEnvironment::GetAllObjects
constexpr uint32_t ScriptBundle_ctor = 3991604425; // CScriptedDataEnvironment::CScriptedDataEnvironment
constexpr uint32_t ScriptBundle_dtor = 3993832650; // CScriptedDataEnvironment::~CScriptedDataEnvironment
constexpr uint32_t ScriptBundle_Read = 3761639893; // CScriptedDataEnvironment::Load

constexpr uint32_t ScriptOpCodes_Handlers = 961751128; // CScriptNativeFunctionMap::s_nativeGlobals
constexpr uint32_t ScriptOpCodes_Handlers_Cast = 2439126103; // OpDynamicCast
constexpr uint32_t ScriptOpCodes_Handlers_New = 2669615409; // OpNew
constexpr uint32_t ScriptOpCodes_Register = 2070546748; // ExportCoreOpcodes

constexpr uint32_t ScriptValidator_CompareType = 4224523662;
constexpr uint32_t ScriptValidator_CompareTypeName = 1156189659;
constexpr uint32_t ScriptValidator_Validate = 898639042; // CScriptDataValidator::Validate
constexpr uint32_t ScriptValidator_ValidateProperty = 560604283; // CScriptDataValidator::ValidatePropertyType

constexpr uint32_t SoundBankManager_ReadSoundBanksJson = 3961524856; // audio::SoundBankManager::LoadSoundBankData

constexpr uint32_t StatsDataSystem_CheckStatFlag = 2954893634; // game::StatsDataSystem::HasFlag
constexpr uint32_t StatsDataSystem_GetStatFlags = 3123320294; // game::StatsDataSystem::GetStatFlags
constexpr uint32_t StatsDataSystem_GetStatRange = 1444748215; // game::StatsDataSystem::GetStatLimits
constexpr uint32_t StatsDataSystem_InitializeParams = 3652194890; // game::StatsDataSystem::PrepareStatsLimits
constexpr uint32_t StatsDataSystem_InitializeRecords = 1299190886; // game::StatsDataSystem::PrepareStatTypeRecordIDs

constexpr uint32_t StreamingSector_dtor = 3420392384; // world::StreamingSector::~StreamingSector
constexpr uint32_t StreamingSector_OnReady = 3972601611; // world::StreamingSector::OnPostLoad
constexpr uint32_t StreamingSector_PostLoad = 3972601611; // world::StreamingSector::OnPostLoad

constexpr uint32_t StreamingSystem_CollectNodeParallel = 288107567; // world::StreamingProxyQuery::CollectSingleParallelFor

constexpr uint32_t StreamingWorld_Serialize = 410718963; // world::StreamingWorld::OnSerialize

constexpr uint32_t TagSystem_AssignTag = 1239092911; // red::TagSystem::Register
constexpr uint32_t TagSystem_UnassignTag = 1875775378; // red::TagSystem::Unregister

constexpr uint32_t TransactionSystem_IsSlotSpawningAnyItem = 3317243811; // game::TransactionSystem::IsSlotSpawningAnyItem

constexpr uint32_t TPPRepresentationComponent_OnAttach = 4129169021; // game::TPPRepresentationComponent::OnAttach
constexpr uint32_t TPPRepresentationComponent_OnItemEquipped = 4010810747; // game::TPPRepresentationComponent::OnItemEquippedVisual
constexpr uint32_t TPPRepresentationComponent_OnItemUnequipped = 1933319146; // game::TPPRepresentationComponent::OnItemUnequipped
constexpr uint32_t TPPRepresentationComponent_RegisterAffectedItem = 3037343626; // game::TPPRepresentationComponent::RegisterAdditionalObjectToDissolve

constexpr uint32_t TweakDB_CreateRecord = 838931066; // game::data::AddRecord
constexpr uint32_t TweakDB_Init = 4053739225;
constexpr uint32_t TweakDB_Load = 63182599; // game::data::TweakDB::LoadOptimized
constexpr uint32_t TweakDB_TryLoad = 464332086; // game::data::TweakDBLoader::LoadMainBlob
constexpr uint32_t TweakDBID_Derive = 4128708098;

constexpr uint32_t VehicleController_ToggleAuxLights = 1883248814;
constexpr uint32_t VehicleGarageComponent_LoadSummonSetup = 1159928678; // ResolveRttiType<THandle<game::device::Clearance>>
constexpr uint32_t VehicleSystem_ToggleGarageVehicle = 3027836941; // game::VehicleSystem::TogglePlayerVehicleInGarage

constexpr uint32_t VisionModeSystem_SetBraindanceMode = 1070077985; // game::VisionModeSystem::SetFocusModeType

constexpr uint32_t VisualController_LoadDependencies = 2912168594; // ent::VisualControllerComponent::Token::ScheduleDependencyStreamingJobs

constexpr uint32_t WorkspotSystem_GetWorkspotInstance = 2234523611; // work::WorkspotSystem::FindInstance_NoLock

constexpr uint32_t WorldNodeInstance_Attach = 3515291207; // world::INodeInstance::PerformAttach
constexpr uint32_t WorldNodeInstance_Detach = 3473806907; // world::INodeInstance::PerformDetach
constexpr uint32_t WorldNodeInstance_Initialize = 624308217; // world::INodeInstance::PerformInitialization
constexpr uint32_t WorldNodeInstance_SetVisibility = 2290487415; // world::INodeInstance::SetVisibility

constexpr uint32_t RawFileReader_Create = 3990695694; // fs::RawFileReader::Create
constexpr uint32_t BaseImageLoader_Load = 4201327110; // img::BaseImageLoader::Load
constexpr uint32_t DynamicTexture_RecreateRenderResource = 312611721; // DynamicTexture::RecreateRenderResource_Safe

constexpr uint32_t CBitmapTexture_CreateRenderResource = 2299990195; // CBitmapTexture::CreateRenderResource

constexpr uint32_t BinaryLoaderAsyncContext_BuildDeserializationJobChain = 2615093182; // serialization::helper::BuildDeserializationJobChain
constexpr uint32_t BinaryLoaderAsyncContext_ExecutePostLoad = 3892979844;
constexpr uint32_t BinaryLoaderAsyncContext_IsCancelRequested = 824908873; // serialization::helper::BinaryLoaderAsyncContext::IsCancelRequested
constexpr uint32_t BinaryLoaderAsyncContext_KickOffImportsFromDependencyCache = 1197026265; // serialization::helper::KickOffImportsFromDependencyCache
constexpr uint32_t BinaryLoaderAsyncContext_LoadFileTableHeader = 3216121256; // serialization::helper::LoadFileTableHeader
constexpr uint32_t BinaryLoaderAsyncContext_LoadObjectData = 780082120; // serialization::helper::LoadObjectData
constexpr uint32_t BinaryLoaderAsyncContext_NotifyFinished = 1147149338; // serialization::helper::NotifyFinished
constexpr uint32_t BinaryLoaderAsyncContext_OnObjectDataLoaded = 461646070; // serialization::helper::OnObjectDataLoaded
constexpr uint32_t BinaryLoaderAsyncContext_ScheduleFinalizeJobs = 4272634361;
constexpr uint32_t BinaryLoaderAsyncContext_SchedulePostLoadJobs = 3599579551;
constexpr uint32_t BinaryLoaderAsyncContext_ctor = 1877546326; // serialization::helper::BinaryLoaderAsyncContext::BinaryLoaderAsyncContext
constexpr uint32_t BinaryLoaderAsyncContext_dtor = 1881150807; // serialization::helper::BinaryLoaderAsyncContext::~BinaryLoaderAsyncContext

constexpr uint32_t BinaryLoader_LoadAsyncWithCallback = 2577814646; // serialization::BinaryLoader::LoadAsyncWithCallback
constexpr uint32_t BinaryLoader_LoadFromMemory = 1175004170; // serialization::BinaryLoader::LoadFromMemory

constexpr uint32_t BinarySaver_SetupExports = 1580605974; // serialization::BinarySaver::SetupExports
constexpr uint32_t BinarySaver_SetupNames = 75702549; // serialization::BinarySaver::SetupNames
constexpr uint32_t BinarySaver_WriteBuffers = 3339791856; // serialization::BinarySaver::WriteBuffers
constexpr uint32_t BinarySaver_WriteExports = 3652267544; // serialization::BinarySaver::WriteExports

constexpr uint32_t DeferredDataBufferType_Serialize = 274538689; // serialization::DeferredDataBufferType::Serialize

constexpr uint32_t DeferredDataBuffer_LoadContentDirect = 2358255561; // serialization::DeferredDataBuffer::Editor_LoadContentDirect
constexpr uint32_t DeferredDataBuffer_SetContentDirect = 3873121680; // serialization::DeferredDataBuffer::Convert_SetContentDirect
constexpr uint32_t DeferredDataBuffer_Serialize = 4145354443; // serialization::DeferredDataBuffer::Serialize

constexpr uint32_t FileTablesBuilder_AddBuffer = 2040469668; // serialization::FileTablesBuilder::AddBuffer
constexpr uint32_t FileTablesBuilder_MapString = 2006784339; // serialization::FileTablesBuilder::MapString
constexpr uint32_t FileTablesBuilder_ctor = 3310165295; // serialization::FileTablesBuilder::FileTablesBuilder
constexpr uint32_t FileTablesBuilder_dtor = 1499008922; // serialization::FileTablesBuilder::~FileTablesBuilder

constexpr uint32_t FileTables_Save = 4134867523; // serialization::FileTables::Save

constexpr uint32_t LoadingContext_ctor = 786501274; // serialization::LoadingContext::LoadingContext

constexpr uint32_t RuntimeTables_LoadExports = 2901686778; // serialization::RuntimeTables::LoadExports

constexpr uint32_t StructureMapper_MapBuffer = 4292550062; // serialization::StructureMapper::MapBuffer
constexpr uint32_t StructureMapper_MapName = 2633307465; // serialization::StructureMapper::MapName
constexpr uint32_t StructureMapper_MapObjects = 3013351939; // serialization::StructureMapper::MapObjects
constexpr uint32_t StructureMapper_MapPointer = 2068061927; // serialization::StructureMapper::MapPointer
constexpr uint32_t StructureMapper_MapResourceDeferredReference = 1505960539; // serialization::StructureMapper::MapResourceDeferredReference
constexpr uint32_t StructureMapper_MapResourceReference = 1221664570; // serialization::StructureMapper::MapResourceReference
constexpr uint32_t StructureMapper_MapType = 1639716971; // serialization::StructureMapper::MapType
constexpr uint32_t StructureMapper_dtor = 1173360434; // serialization::StructureMapper::~StructureMapper

constexpr uint32_t AsyncIO_Instance = 2124810438; // GAsyncIO
constexpr uint32_t AsyncIO_GetFileSize = 3535014798; // io::AsyncIO::GetFileSize
constexpr uint32_t AsyncIO_BeginRead = 1869289614; // io::AsyncIO::BeginRead
constexpr uint32_t AsyncIO_FinishAsyncRead = 1167012136;
constexpr uint32_t AsyncIO_ReadFileInline = 2239638506; // serialization::helper::ReadFileInline

constexpr uint32_t PackageBuilder_AppendPackage = 1080759159; // red::PackageBuilder::AppendPackage
constexpr uint32_t PackageBuilder_BuildPackage = 1573789409; // red::PackageBuilder::BuildPackage
constexpr uint32_t PackageBuilder_Initialize = 1944983789; // red::PackageBuilder::Initialize
constexpr uint32_t PackageBuilder_OverrideObject = 1120868308; // red::PackageBuilder::OverrideObject
constexpr uint32_t PackageBuilder_ReadObject = 2048660705; // red::PackageBuilder::ReadObject
constexpr uint32_t PackageBuilder_ReadRootObject = 3819313648; // red::PackageBuilder::ReadRootObject
constexpr uint32_t PackageBuilder_WriteObjectWithDefault = 3705083463; // red::PackageBuilder::WriteObject
constexpr uint32_t PackageBuilder_ctor = 2676296231; // red::PackageBuilder::PackageBuilder
constexpr uint32_t PackageBuilder_dtor = 2678131240; // red::PackageBuilder::~PackageBuilder
constexpr uint32_t PackageLayoutSaver_WriteLayout = 1754602396; // red::PackageLayoutSaver::WriteLayout
constexpr uint32_t PackageStream_Write = 681840083; // red::PackageStream::Write

constexpr uint32_t Compression_EnsureOodleInit = 3671003851; // compression::kraken::helper::EnsureOodleInit
}

// clang-format on
