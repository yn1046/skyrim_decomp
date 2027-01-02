// Source exposure: mixed (the pinned image listing; through the included headers, community declarations, the 2013 map names, CrashLogger names, the image's type information and the Fallout 4, Fallout 3 and New Vegas sibling sources).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Obj55a900, Obj55a900::blocks, items, indices, unk60, unk68: GUESS(low); the class of the merged constructor at 0x55a900
// ReleasedArray55a9a0, T, BlockMap55a9a0, block, it, i: GUESS(low)
// Block_55b7c0, Group_55b7c0, Entry_55b7c0: from unmapped/support/FreeFunction_55b7c0.h, labelled there; that function makes the blocks and stores them in this table
// Item_55b4c0, IndexEntry_55b4c0: from unmapped/support/FreeFunction_55b4c0.h, labelled there; that function sorts these two arrays
// BSTHashMap, BSTScatterTable: from bscore/BSTHashMap_3dad50.h, labelled there; BSTArray, BSTArrayHeapAllocator, ReleaseStorage: from bscore/BSTArray_ce0a20.h, labelled there
// FreeMemory: from bscore/BSString_60b4f0.h, labelled there; NiPointer, NiRefObject: from gamebryo/nimain/NiPointer.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSString_60b4f0.h"
#include "bscore/BSTArray_ce0a20.h"
#include "bscore/BSTHashMap_3dad50.h"
#include "gamebryo/nimain/NiPointer.h"
#include "unmapped/support/FreeFunction_55b4c0.h"
#include "unmapped/support/FreeFunction_55b7c0.h"

// The transform groups, stored under a number.
using BlockMap55a9a0 = BSTHashMap<std::uint32_t, Block_55b7c0>;

// noinline: the image calls this destructor out of line, at 0x55c1c0. The merged bsscript/Key55c1c0.cpp compiles that address as
// KillTable of a table with unknown types; that the destructor does nothing else, so that both have one body, is a guess.
extern template BSTScatterTable<std::uint32_t, Block_55b7c0>::~BSTScatterTable();

// An array that gives its storage back at the end.
template <class T>
class ReleasedArray55a9a0 : public BSTArray<T, BSTArrayHeapAllocator>
{
public:
    // Gives the storage back.
    ~ReleasedArray55a9a0() { this->ReleaseStorage(); }
};

// guess: draws many instances of one shape. Declared again because unmapped/support/Obj55a900_55a900.h only declares the destructors of its members
// and keeps the table entries untyped, while this destructor walks over the entries and has the other destructors inlined.
class Obj55a900
{
public:
    ~Obj55a900();  // compared: 0x55a9a0

    BlockMap55a9a0                         blocks;   // 00
    ReleasedArray55a9a0<Item_55b4c0>       items;    // 30
    ReleasedArray55a9a0<IndexEntry_55b4c0> indices;  // 48
    NiPointer<NiRefObject>                 unk60;    // 60; unmapped/support/Obj55abc0.h shows that this is a shape and the next one its copy
    NiPointer<NiRefObject>                 unk68;    // 68
};
static_assert(offsetof(Obj55a900, items) == 0x30, "Obj55a900::items offset");
static_assert(offsetof(Obj55a900, indices) == 0x48, "Obj55a900::indices offset");
static_assert(offsetof(Obj55a900, unk60) == 0x60, "Obj55a900::unk60 offset");
static_assert(offsetof(Obj55a900, unk68) == 0x68, "Obj55a900::unk68 offset");
static_assert(sizeof(Obj55a900) == 0x70, "Obj55a900 size");
