// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// hkStringMap, AllocatorTag, Insert, GetWithDefault, table, count, mask, unk10, a_tag, a_key, a_value, a_default: GUESS(low) STANDIN
#pragma once

#include <cstdint>

// A hash map from texts to numbers or addresses.
class hkStringMap
{
public:
    // An empty value that picks the constructor.
    struct AllocatorTag
    {
    };

    explicit hkStringMap(AllocatorTag a_tag);  // callee at 0xab5560
    ~hkStringMap();                            // callee at 0xab55b0

    void          Insert(const char* a_key, std::uint64_t a_value);                  // callee at 0xab5b10
    std::uint64_t GetWithDefault(const char* a_key, std::uint64_t a_default) const;  // callee at 0xab5ab0

    void*         table;  // 00
    std::int32_t  count;  // 08
    std::int32_t  mask;   // 0C
    std::uint64_t unk10;  // 10
};
static_assert(sizeof(hkStringMap) == 0x18, "hkStringMap size");
