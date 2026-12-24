#pragma once

namespace Raw
{
constexpr auto InitTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_Init,
    /* type = */ void (*)(void*, void*)>();

constexpr auto LoadTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_Load,
    /* type = */ void (*)(Red::TweakDB*, bool, Red::CString&)>();

constexpr auto TryLoadTweakDB = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_TryLoad,
    /* type = */ bool (*)(void*, Red::TweakDB*, Red::CString&, void*, bool)>();

constexpr auto CreateRecord = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDB_CreateRecord,
    /* type = */ void (*)(Red::TweakDB*, uint32_t, Red::TweakDBID)>();

constexpr auto CreateTweakDBID = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDBID_Derive,
    /* type = */ void (*)(Red::TweakDBID* aOut, const Red::StringView& aSuffix, Red::TweakDBID aBase)>();

constexpr auto ResolveTweakDBID = Core::RawFunc<
    /* addr = */ Red::AddressLib::TweakDBID_ToString,
    /* type = */ void (*)(void* aContext, Red::CStackFrame& aFrame, Red::CString&, void* aType)>();
}

namespace Red
{
template<typename T>
T* GetFlatPtr(TweakDBID aFlatID)
{
    auto tweakDB = TweakDB::Get();

    std::shared_lock _(tweakDB->mutex00);

    auto* flatValue = tweakDB->GetFlatValue(aFlatID);

    if (flatValue == nullptr)
        return nullptr;

    return flatValue->GetValue<T>();
}

template<typename T>
T GetFlatValue(TweakDBID aFlatID)
{
    auto* flatPtr = GetFlatPtr<T>(aFlatID);

    if (flatPtr == nullptr)
        return {};

    return *flatPtr;
}

template<typename T>
T GetFlat(TweakDBID aFlatID)
{
    auto* flatPtr = GetFlatPtr<T>(aFlatID);

    if (flatPtr == nullptr)
        return {};

    return *flatPtr;
}

template<typename T>
void SetFlat(TweakDBID aFlatID, T&& aValue)
{
    auto tweakDB = TweakDB::Get();

    const auto type = GetType<T>();
    const auto offset = tweakDB->CreateFlatValue({type, &aValue});

    aFlatID.SetTDBOffset(offset);

    std::shared_lock _(tweakDB->mutex00);

    tweakDB->flats.InsertOrAssign(aFlatID);
}

template<typename T>
TweakDBID CreateFlat(TweakDBID aFlatID, T&& aValue)
{
    auto tweakDB = TweakDB::Get();

    const auto type = GetType<T>();
    const auto offset = tweakDB->CreateFlatValue({type, &aValue});

    aFlatID.SetTDBOffset(offset);
    tweakDB->AddFlat(aFlatID);

    return aFlatID;
}

template<typename T>
TweakDBID CreateFlat(TweakDBID aRecordID, const char* aProp, T&& aValue)
{
    return CreateFlat({aRecordID, aProp}, std::forward<T>(aValue));
}

template<typename I, typename T = std::remove_const_t<typename std::iterator_traits<I>::value_type>>
void AppendToFlat(TweakDBID aFlatID, const I& aBegin, const I& aEnd)
{
    auto tweakDB = TweakDB::Get();

    auto flat = tweakDB->GetFlatValue(aFlatID);
    if (!flat)
        return;

    auto data = flat->GetValue();
    if (data.type->GetType() != ERTTIType::Array)
        return;

    auto copy = *reinterpret_cast<DynArray<T>*>(data.value);
    for (auto value = aBegin; value != aEnd; value++)
    {
        if (!copy.Contains(*value))
        {
            copy.PushBack(*value);
        }
    }

    const auto offset = tweakDB->CreateFlatValue({data.type, &copy});
    aFlatID.SetTDBOffset(offset);

    {
        std::unique_lock _(tweakDB->mutex00);
        tweakDB->flats.InsertOrAssign(aFlatID);
    }
}

template<typename I, typename T = std::remove_const_t<typename std::iterator_traits<I>::value_type>>
void AppendToFlat(TweakDBID aRecordID, const char* aProp, const I& aBegin, const I& aEnd)
{
    AppendToFlat({aRecordID, aProp}, aBegin, aEnd);
}

template<typename V>
void AppendToFlat(TweakDBID aFlatID, const V& aValues)
{
    AppendToFlat(aFlatID, aValues.begin(), aValues.end());
}

template<typename V>
void AppendToFlat(TweakDBID aRecordID, const char* aProp, const V& aValues)
{
    AppendToFlat({aRecordID, aProp}, aValues.begin(), aValues.end());
}

inline TweakDBID CreateRecord(TweakDBID aRecordID, const char* aType)
{
    auto tweakDB = TweakDB::Get();

    const auto hash = Murmur3_32(reinterpret_cast<const uint8_t*>(aType), strlen(aType));

    using CreateTDBRecord_t = void (*)(TweakDB*, uint32_t, TweakDBID);
    static UniversalRelocFunc<CreateTDBRecord_t> CreateTDBRecord(Detail::AddressHashes::TweakDB_CreateRecord);
    CreateTDBRecord(tweakDB, hash, aRecordID);

    return aRecordID;
}

inline bool CreateRecordAlias(TweakDBID aRecordID, TweakDBID aAliasID)
{
    auto tweakDB = TweakDB::Get();

    std::unique_lock _(tweakDB->mutex01);

    auto record = tweakDB->recordsByID.Get(aRecordID);

    if (!record)
        return false;

    tweakDB->recordsByID.Insert(aAliasID, *record);
    return true;
}

inline void UpdateRecord(TweakDBID aRecordID)
{
    auto tweakDB = TweakDB::Get();

    tweakDB->UpdateRecord(aRecordID);
}

inline bool RecordExists(TweakDBID aRecordID)
{
    auto tweakDB = TweakDB::Get();

    std::shared_lock _(tweakDB->mutex01);

    return tweakDB->recordsByID.Get(aRecordID);
}

inline bool RecordExists(TweakDBID aRecordID, CClass* aRecordType)
{
    auto tweakDB = TweakDB::Get();

    std::shared_lock _(tweakDB->mutex01);

    auto record = tweakDB->recordsByID.Get(aRecordID);
    if (!record)
        return false;

    return record->instance->GetType()->IsA(aRecordType);
}

template<typename R>
DynArray<Handle<R>> GetRecords()
{
    auto tweakDB = TweakDB::Get();

    std::shared_lock _(tweakDB->mutex01);

    auto* records = tweakDB->recordsByType.Get(GetType<R>());

    if (!records)
        return {};

    return *std::bit_cast<DynArray<Handle<R>>*>(records);
}

inline CString ResolveTweakDBID(TweakDBID aID)
{
    constexpr uint8_t ParamOp = 27;
    constexpr uint8_t ParamEndOp = 38;
    constexpr uint32_t OpSize = sizeof(ParamOp);
    constexpr uint32_t PointerSize = sizeof(void*);
    constexpr uint32_t MaxParams = 11;
    constexpr uint32_t CodeSize = (MaxParams * (OpSize + PointerSize * 2)) + OpSize;

    char code[CodeSize];
    CStackFrame frame(nullptr, code);
    *frame.code = ParamOp;
    frame.code += OpSize;
    *reinterpret_cast<void**>(frame.code) = GetType<TweakDBID>();
    frame.code += PointerSize;
    *reinterpret_cast<void**>(frame.code) = &aID;
    frame.code += PointerSize;
    *frame.code = ParamEndOp;
    frame.code += OpSize;
    frame.code = code;

    CString str;
    Raw::ResolveTweakDBID(nullptr, frame, str, nullptr);

    return str;
}

inline CString ToStringDebug(TweakDBID aID)
{
    CString str;
    CallStatic("gamedataTDBIDHelper", "ToStringDEBUG", str, aID);

    return str;
}

#pragma pack(push, 1)
template<typename T>
struct TweakDBFlatAccessor
{
    operator T*() const
    {
        EnsureValid();

        return GetFlatPtr<T>(id);
    }

    operator T&() const
    {
        EnsureValid();

        return *GetFlatPtr<T>(id);
    }

    void EnsureValid()
    {
        // TODO
    }

    bool IsValid() const
    {
        return generation == TweakDB::Get()->unk160;
    }

    void Invalidate()
    {
        generation -= 1;
    }

    TweakDBID id;             // 00
    SharedSpinLock lock;      // 08
    uint8_t generation;       // 09
    uint8_t pad0A[0xC - 0xA]; // 0A
};
#pragma pack(pop)
RED4EXT_ASSERT_SIZE(TweakDBFlatAccessor<int32_t>, 0xC);
}
