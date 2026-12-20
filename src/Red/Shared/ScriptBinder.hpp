#pragma once

#include "Red/Shared/ScriptBundle.hpp"
#include "Red/Shared/ScriptReport.hpp"
#include "Red/Shared/ScriptSystem.hpp"

namespace Red
{
struct ScriptFile
{
    uint32_t hash;
    uint32_t crc;
    CString path;
};

using FileResolver = std::function<ScriptFile*(uint32_t)>;

struct ScriptBinder
{
    ScriptBinder(CRTTISystem* aRtti, const FileResolver& aFileResolver);

    bool ResolveNatives(DynArray<ScriptDefinition*>& aDefinitions, ScriptReport& aReport);
    void ResolveTypes(DynArray<ScriptDefinition*>& aDefinitions);
    bool CreateClass(ScriptClass* aClass, ScriptReport& aReport);
    bool CreateEnum(ScriptEnum* aEnum, ScriptReport& aReport);
    bool CreateBitfield(ScriptBitfield* aBitfield, ScriptReport& aReport);
    bool CreateProperties(ScriptClass* aClass, ScriptReport& aReport);
    bool CreateFunction(ScriptFunction* aFunc, ScriptReport& aReport);
    void TranslateBytecode(DynArray<ScriptDefinition*>& aDefinitions);

    CRTTISystem* rtti;
    FileResolver fileResolver;
};
}

namespace Raw::ScriptBinder
{
constexpr auto ResolveNatives = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_ResolveNatives,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::DynArray<Red::ScriptDefinition*>& aDefinitions,
                          Red::ScriptReport& aReport)>();

constexpr auto ResolveTypes = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_ResolveTypes,
    /* type = */ void (*)(Red::ScriptBinder* aBinder, Red::DynArray<Red::ScriptDefinition*>& aDefinitions)>();

constexpr auto CreateClass = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateClass,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptClass* aClass, Red::ScriptReport& aReport)>();

constexpr auto CreateEnum = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateEnum,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptEnum* aEnum, Red::ScriptReport& aReport)>();

constexpr auto CreateBitfield = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateBitfield,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptBitfield* aBitfield, Red::ScriptReport& aReport)>();

constexpr auto CreateProperties = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateProperties,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptClass* aClass, Red::ScriptReport& aReport)>();

constexpr auto CreateFunctions = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateFunctions,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::DynArray<Red::ScriptDefinition*>& aDefinitions,
                          Red::ScriptReport& aReport)>();

constexpr auto CreateFunction = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_CreateFunction,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptFunction* aFunc, Red::ScriptReport& aReport)>();

constexpr auto TranslateBytecode = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_TranslateBytecode,
    /* type = */ void (*)(Red::ScriptBinder* aBinder, Red::ScriptDefinition* aDefinition)>();

constexpr auto BindBaseScripts = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_BindBaseScripts,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::ScriptBundle* aBundle, Red::ScriptReport& aReport,
                          bool a4)>();

constexpr auto BindModdedScripts = Core::RawFunc<
    /* addr = */ Red::AddressLib::ScriptBinder_BindModdedScripts,
    /* type = */ bool (*)(Red::ScriptBinder* aBinder, Red::DynArray<Red::ModEnv*>& aModEnvs,
                          Red::ScriptBundle* aRootBundle, Red::ScriptReport& aReport)>();
}

namespace Red
{
inline ScriptBinder::ScriptBinder(CRTTISystem* aRtti, const FileResolver& aFileResolver)
    : rtti(aRtti)
    , fileResolver(aFileResolver)
{
}

inline bool ScriptBinder::ResolveNatives(DynArray<ScriptDefinition*>& aDefinitions, ScriptReport& aReport)
{
    return Raw::ScriptBinder::ResolveNatives(this, aDefinitions, aReport);
}

inline void ScriptBinder::ResolveTypes(DynArray<ScriptDefinition*>& aDefinitions)
{
    Raw::ScriptBinder::ResolveTypes(this, aDefinitions);
}

inline bool ScriptBinder::CreateClass(ScriptClass* aClass, ScriptReport& aReport)
{
    return Raw::ScriptBinder::CreateClass(this, aClass, aReport);
}

inline bool ScriptBinder::CreateEnum(ScriptEnum* aEnum, ScriptReport& aReport)
{
    return Raw::ScriptBinder::CreateEnum(this, aEnum, aReport);
}

inline bool ScriptBinder::CreateBitfield(ScriptBitfield* aBitfield, ScriptReport& aReport)
{
    return Raw::ScriptBinder::CreateBitfield(this, aBitfield, aReport);
}

inline bool ScriptBinder::CreateProperties(ScriptClass* aClass, ScriptReport& aReport)
{
    return Raw::ScriptBinder::CreateProperties(this, aClass, aReport);
}

inline bool ScriptBinder::CreateFunction(ScriptFunction* aFunc, ScriptReport& aReport)
{
    return Raw::ScriptBinder::CreateFunction(this, aFunc, aReport);
}

inline void ScriptBinder::TranslateBytecode(DynArray<ScriptDefinition*>& aDefinitions)
{
    for (const auto definition : aDefinitions)
    {
        if (definition->GetType() == EScriptDefinition::Function)
        {
            Raw::ScriptBinder::TranslateBytecode(this, definition);
        }
    }
}
}
