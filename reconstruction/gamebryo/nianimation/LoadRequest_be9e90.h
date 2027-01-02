// Source exposure: mixed (the pinned image listing; existing reconstructed declarations; community headers, run-time type information, CrashLogger PDB names and sibling sources through the included headers).
// Code origin: original reconstruction from the pinned image listing; the append steps are adapted from the merged bscore/BSTArray_301750.h and the request view from the merged AnimationFileManagerSingleton_be77e0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: EndArray_be9e90::AddMoved and EndArray_be9e90::ConstructMoved from BSTArray::Add and the merged bscore/BSTArray_301750.h, with an element that is moved instead of copied
// LoadRequest_be9e90, files, loaded, id, callback, function, context, notify, unk00, unk58, unk61: GUESS(low) STANDIN; the request LoadRequest_be77e0 of AnimationFileManagerSingleton_be77e0.h, declared again because its lists hold plain pointers there and its array header does not go with the one included here
// LoadRequest_be9e90::LoadFiles, LoadRequest_be9e90::FileHandle, a_priority, memoryContext, kAnimationMemoryContext, entry, option, result: GUESS(low)
// kNone, kBusy: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); values of BSResource::ErrorCode, plain integers here as in AnimationFileManagerSingleton_be93f0.h
// EndArray_be9e90, IsEmpty, Last, RemoveLast, ConstructMoved, AddMoved, a_start, a_count, a_item, item, index: GUESS(low) STANDIN
// Functionbc5230, a_file, a_out, a_arg3, a_arg5, g_unk20c5ce0: GUESS(low); the names of AnimationFileManagerSingleton_be93f0.h, which passes null for the third and the fourth parameter and has no type for the handle
// g_unk326fbb8: GUESS(low)
// AutoMemContext: from bscore/AutoMemContext.h, labelled there
// BSTArray, BSTArrayBase, BSTArrayHeapAllocator, BSTArrayAllocatorFunctor, BSResource, BSResource::ID, EntryHandle42bf50, Databasebc7470: from bssystem/BSQueuedResourceCollection_42bf50.h and the headers it includes, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/AutoMemContext.h"
#include "../../bssystem/BSQueuedResourceCollection_42bf50.h"

// The two codes of Functionbc5230 after which the entry is kept: no error, and a file that somebody loads already.
constexpr std::int32_t kNone = 0;
constexpr std::int32_t kBusy = 6;

// guess: the memory context that animation files are loaded in.
constexpr std::uint32_t kAnimationMemoryContext = 0x3A;

// Gets the entry of a file into a_out and returns a code. Callee at 0xbc5230.
std::int32_t Functionbc5230(const BSResource::ID& a_file, EntryHandle42bf50<Databasebc7470>& a_out, bool a_arg3, std::uint32_t a_priority, const std::uint64_t* a_arg5);

extern const std::uint64_t g_unk20c5ce0;  // data at 0x20c5ce0
extern const std::uint64_t g_unk326fbb8;  // data at 0x326fbb8

// The engine array with the steps at its end, which the included BSTArray leaves out.
template <class T>
class EndArray_be9e90 : public BSTArray<T>
{
public:
    // Whether the array has no elements.
    bool IsEmpty() const { return this->_size == 0; }

    // The last element of an array that has one.
    T& Last() { return (*this)[this->_size - 1]; }

    // Takes the last element out of an array that has one.
    void RemoveLast()
    {
        this->DestructItems(this->_size - 1, 1);
        --this->_size;
    }

    // Builds elements in raw storage, each from what the element before left in a_item.
    void ConstructMoved(std::uint32_t a_start, std::uint32_t a_count, T&& a_item)
    {
        T* item = static_cast<T*>(this->data()) + a_start;
        for (std::uint32_t i = 0; i < a_count; ++i) {
            new (item) T(static_cast<T&&>(a_item));
            ++item;
        }
    }

    // Appends an element that takes over a_item; without memory a_item stays as it is. Returns the index of the element, or kNoIndex.
    std::uint32_t AddMoved(T&& a_item)
    {
        const std::uint32_t index = this->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), this->_capacity, sizeof(T));
        if (index != BSTArrayBase::kNoIndex) {
            ConstructMoved(index, 1, static_cast<T&&>(a_item));
        }
        return index;
    }
};

// A request to load a list of animation files.
class LoadRequest_be9e90
{
public:
    using FileHandle = EntryHandle42bf50<Databasebc7470>;

    bool LoadFiles(std::uint32_t a_priority);  // compared: 0xbe9e90

    std::uint32_t                   unk00;     // 00
    EndArray_be9e90<BSResource::ID> files;     // 08
    EndArray_be9e90<FileHandle>     loaded;    // 20
    std::uint32_t                   id;        // 38
    void*                           callback;  // 40
    void*                           function;  // 48
    void*                           context;   // 50
    void*                           unk58;     // 58
    bool                            notify;    // 60
    bool                            unk61;     // 61
};
static_assert(offsetof(LoadRequest_be9e90, files) == 0x08, "LoadRequest_be9e90::files offset");
static_assert(offsetof(LoadRequest_be9e90, loaded) == 0x20, "LoadRequest_be9e90::loaded offset");
static_assert(offsetof(LoadRequest_be9e90, unk61) == 0x61, "LoadRequest_be9e90::unk61 offset");
