// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers, CommonLibSSE-NG declarations and CrashLogger PDB names and layouts).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkaQuantizedAnimation_bfe880: EXE_RTTI STANDIN; hkaQuantizedAnimation under a name of its own, because the merged partial views of that class differ
// data, endian, skeleton: GUESS(low) STANDIN; the bytes the builder packs, the word behind them and the skeleton; the merged hkaQuantizedAnimation_c4b070.h has the first and the last as m_data and m_skeleton
// TrackTolerances_bfe880, palette, transformIndices, slotIndices: GUESS(low); named for what the constructor does with them
// Builder_bfe880: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN; the constructor of hkaQuantizedAnimationBuilder, whose merged view declares none
// DefaultTolerance_bfe880, ToleranceArray_bfe880, Allocate, ToleranceBlock_bfe880, elements, count, flags: GUESS(low)
// a_binding, a_skeleton, a_tolerances, a_animation, a_count, a_capacity, a_array, capacity, bytes, block, memory, i: GUESS(low)
// QuantizedBuild: declared and labelled in unmapped/support/FreeFunction_bfef60.h
// hkaAnimation, hkArray: declared and labelled in bshavok/hkaAnimation_c49ca0.h and the header it includes
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "bshavok/hkaAnimation_c49ca0.h"
#include "unmapped/support/FreeFunction_bfef60.h"

// A few sets of tolerances, and the set that each bone and each slot uses.
struct TrackTolerances_bfe880
{
    hkArray<QuantizedBuild::Tolerance> palette;           // 00
    hkArray<std::int32_t>              transformIndices;  // 10
    hkArray<std::int32_t>              slotIndices;       // 20
};
static_assert(offsetof(TrackTolerances_bfe880, slotIndices) == 0x20, "slot indices offset");

// Joint motion over time with the values of each track packed into 16 bits.
class hkaQuantizedAnimation_bfe880 : public hkaAnimation
{
public:
    // Packs the animation of a binding. Each bone and each slot has its own tolerances.
    hkaQuantizedAnimation_bfe880(const QuantizedBuild::Binding& a_binding, const QuantizedBuild::Skeleton& a_skeleton,
        const TrackTolerances_bfe880& a_tolerances);  // compared: 0xbfe880
    ~hkaQuantizedAnimation_bfe880() override;

    hkArray<std::uint8_t>           data;      // 38
    std::uint32_t                   endian;    // 48
    const QuantizedBuild::Skeleton* skeleton;  // 50
};
static_assert(offsetof(hkaQuantizedAnimation_bfe880, skeleton) == 0x50, "skeleton offset");

// The builder, bound to the animation that it fills.
struct Builder_bfe880 : QuantizedBuild::hkaQuantizedAnimationBuilder
{
    explicit Builder_bfe880(hkaQuantizedAnimation_bfe880& a_animation);  // callee at 0xbfef30
};

// Tolerances that start with the default limits.
struct DefaultTolerance_bfe880 : QuantizedBuild::Tolerance
{
    DefaultTolerance_bfe880();  // callee at 0xbfe670
};

// Room for a number of tolerances, as the builder takes them. It does not own its elements.
// guess: two classes for one buffer. One class that also gives the block back does not match while the builder is only declared.
struct ToleranceArray_bfe880 : QuantizedBuild::Storage<QuantizedBuild::Tolerance>
{
    explicit ToleranceArray_bfe880(int a_count)
    {
        int capacity = a_count;
        const int count = capacity;
        QuantizedBuild::Tolerance* const block = count ? Allocate(capacity) : nullptr;
        data = block;
        size = count;
        flags = capacity ? capacity : INT32_MIN;
    }

private:
    // Takes a block for a number of elements; the heap may grant more than that.
    static QuantizedBuild::Tolerance* Allocate(int& a_capacity)
    {
        int bytes = a_capacity * static_cast<int>(sizeof(QuantizedBuild::Tolerance));
        void* const memory = QuantizedBuild::HeapAllocator().Allocate(bytes);
        a_capacity = bytes / static_cast<int>(sizeof(QuantizedBuild::Tolerance));
        return static_cast<QuantizedBuild::Tolerance*>(memory);
    }
};

// Owns the elements of such an array while the builder reads it: constructs them, and gives their block back at the end.
struct ToleranceBlock_bfe880
{
    explicit ToleranceBlock_bfe880(const ToleranceArray_bfe880& a_array) :
        elements(a_array.data), count(a_array.size), flags(a_array.flags)
    {
        for (int i = 0; i < count; ++i) {
            new (&elements[i]) DefaultTolerance_bfe880;
        }
    }
    ToleranceBlock_bfe880(const ToleranceBlock_bfe880&) = delete;
    ToleranceBlock_bfe880& operator=(const ToleranceBlock_bfe880&) = delete;
    ~ToleranceBlock_bfe880()
    {
        if ((flags & INT32_MIN) == 0) {
            QuantizedBuild::HeapAllocator().Release(elements, (flags & 0x3fffffff) * static_cast<int>(sizeof(QuantizedBuild::Tolerance)));
        }
    }

    QuantizedBuild::Tolerance* const elements;  // 00
    const int                        count;     // 08
    const int                        flags;     // 0C
};
