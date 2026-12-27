#pragma once

namespace Red
{
template<typename T>
struct HashSet
{
    T* entries;                 // 00
    void* buckets;              // 08
    uint32_t size;              // 10
    uint32_t capacity;          // 14
    uint8_t unk18[0x38 - 0x18]; // 18
};
RED4EXT_ASSERT_SIZE(HashSet<void*>, 0x38);
RED4EXT_ASSERT_OFFSET(HashSet<void*>, entries, 0x0);
RED4EXT_ASSERT_OFFSET(HashSet<void*>, buckets, 0x8);
RED4EXT_ASSERT_OFFSET(HashSet<void*>, size, 0x10);
RED4EXT_ASSERT_OFFSET(HashSet<void*>, capacity, 0x14);
}
