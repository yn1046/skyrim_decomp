// Source exposure: mixed (public Fallout 4 sibling and pinned image listing).
// Code origin: adapted from the sibling decompilation using the shared page table declarations.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1422f0000_1_o2.cpp:461
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1422f0000_1_o2.cpp:419
// MapRange, AddRef, badSize: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// Allocate: GUESS(low); the starter's allocation method at 0x1190480
// Adapted bodies: Header_1190ce0::AddRef from HeapHeader::AddRef at line 419, using the starter and header types shared with UnmapRange.
#pragma once

#include "PageTable_1190ce0.h"
#include <cstring>

struct Starter_1190ce0
{
    void* Allocate(std::uint64_t size, std::uint64_t align);  // 0x1190480
};

// Allocate a missing level and count a reference from this range.
template <class T, std::uint64_t N>
inline bool Header_1190ce0<T, N>::AddRef(Starter_1190ce0* starter)
{
    if (!pTable) {
        pTable = static_cast<T*>(starter->Allocate(sizeof(T) * N, sizeof(void*) * N));
        if (!pTable) {
            return false;
        }
        std::memset(pTable, 0, sizeof(T) * N);
    }
    ++RefCount;
    return true;
}
