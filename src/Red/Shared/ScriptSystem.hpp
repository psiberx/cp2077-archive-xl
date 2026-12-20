#pragma once

#include "Red/Shared/ScriptBundle.hpp"

namespace Red
{
struct ModEnv
{
    CString scriptBlob;       // 00
    CString modDir;           // 20
    DynArray<uint32_t> unk40; // 40
    uint8_t unk50;            // 50
    void* unk58;              // 58
    uint8_t unk60;            // 60
    void* unk68;              // 68
    ScriptBundle* bundle;     // 70
    DynArray<uint64_t> unk78; // 78
};
RED4EXT_ASSERT_SIZE(ModEnv, 0x88);
}
