// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names; through the included headers, the sources named there; the New Vegas sibling, by the similarity check only).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkbHandIkDriver: EXE_RTTI STANDIN; declared again because the merged bshavok/hkbAnimationBindingWithTriggers_af9940.h does not name the element type of its array
// hkbHandIkDriverInfo: EXE_RTTI STANDIN; declared again because the merged bshavok/hkbHandIkDriverInfo_add2e0.h brings another hkReferencedObject and has no members
// hkbHandle: from bshavok/hkbClosestLocalFrameCollector_b279a0.h, labelled there
// NodeFinder_b1eb60, FindByName: as in the merged bshavok/NodeFinder_b1eb60.h, labelled there; a handle stands here for its result
// setup, a_finder, a_info, HandData, target, previousTarget, unk60, Hand, unk00, handBoneName, hands, unk20, isInitialized, ClearWords, a_to, a_numBytes, a_array, a_size, a_first, a_count, DestroyElements, ConstructElements, ResizeElements, a_name, a_out, GetName: GUESS(low)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/havok/common/scenedata/environment/hkxenvironment.cpp:131 resembles DestroyElements (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "bshavok/hkbClosestLocalFrameCollector_b279a0.h"

// Destroys a_count elements, the last one first.
template <class T>
inline void DestroyElements(T* a_first, int a_count)
{
    for (int i = a_count - 1; i >= 0; --i) {
        a_first[i].~T();
    }
}

// Constructs a_count elements in memory that holds none.
template <class T>
inline void ConstructElements(T* a_first, int a_count)
{
    for (int i = 0; i < a_count; ++i) {
        ::new (&a_first[i]) T;
    }
}

// Gives an array a_size elements: destroys the ones it has too many and constructs the ones it lacks.
template <class T>
// hot path: Havok inlines the resize of an array into the code that owns it
__forceinline void ResizeElements(hkArray<T>& a_array, int a_size)
{
    a_array.reserve(a_size);
    DestroyElements(a_array._data + a_size, a_array._size - a_size);
    ConstructElements(a_array._data + a_array._size, a_size - a_array._size);
    a_array._size = a_size;
}

// Sets a block to zero, one word after the other.
inline void ClearWords(void* a_to, std::size_t a_numBytes)
{
    std::int32_t* to = static_cast<std::int32_t*>(a_to);
    for (int i = static_cast<int>(a_numBytes >> 2) - 1; i >= 0; --i) {
        *to++ = 0;
    }
}

// Finds the node of a character by its name and describes it in a handle.
class NodeFinder_b1eb60
{
public:
    bool FindByName(const char* a_name, hkbHandle& a_out);  // callee at 0xb1eb60
};

// The description of the hands that the driver moves.
class hkbHandIkDriverInfo : public hkReferencedObject
{
public:
    struct Hand
    {
        std::uint8_t unk00[0x58];  // 00
        hkStringPtr  handBoneName;  // 58

        // The name without the low bit that marks an owned copy.
        const char* GetName() const { return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(handBoneName._data) & ~static_cast<std::uintptr_t>(1)); }
    };
    static_assert(sizeof(Hand) == 0x60, "hkbHandIkDriverInfo::Hand size");

    hkArray<Hand> hands;  // 10
};

// Moves the hands of a character towards targets.
class hkbHandIkDriver : public hkReferencedObject
{
public:
    // What is kept for one hand.
    struct HandData
    {
        hkbHandle    target;          // 00
        hkbHandle    previousTarget;  // 30
        std::uint8_t unk60[0x90];     // 60
    };
    static_assert(sizeof(HandData) == 0xF0, "hkbHandIkDriver::HandData size");

    // Makes one entry for each described hand and looks up the bone of each.
    void setup(NodeFinder_b1eb60& a_finder, const hkbHandIkDriverInfo& a_info);  // compared: 0xafac10

    hkArray<HandData> hands;    // 10
    bool              isInitialized;  // 20
};
static_assert(offsetof(hkbHandIkDriver, isInitialized) == 0x20, "hkbHandIkDriver::isInitialized offset");
