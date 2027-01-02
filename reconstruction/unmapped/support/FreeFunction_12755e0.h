// Source exposure: mixed (the executable's run-time type information, community headers, sibling game-code names and bodies, 2013 map names and CrashLogger PDB names through bscore/BSTArray_ce0a20.h, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the array comes from bscore/BSTArray_ce0a20.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: none in this file; array methods come from bscore/BSTArray_ce0a20.h, labelled there.
// BSTArray, BSTArrayHeapAllocator: from bscore/BSTArray_ce0a20.h, labelled there
// Element_12755e0, Item_12755e0, EntryList_12755e0, Source_12755e0, Owner_12755e0, InitBase_1279990, MakeItem_12ea760, Function12755e0, Unk_01, Unk_02, Unk_03, Matches, unk08, unk10, key, first, last, count, inlineItems, begin, size, unk000, primaryEntry, entries, unk00, primary, items, a_other, a_self, a_source, a_entry: GUESS(low) STANDIN
#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "../../bscore/BSTArray_ce0a20.h"

// Opaque 0x5A8-byte entry record passed by address to MakeItem_12ea760.
struct Element_12755e0
{
    std::uint64_t unk00;         // 000
    std::uint8_t  unk08[0x5A0];  // 008
};
static_assert(sizeof(Element_12755e0) == 0x5A8, "Element_12755e0 size");

// Virtual item managed through std::shared_ptr; compared for equality via slot 4 and sorted by key at +0x18.
class Item_12755e0
{
public:
    virtual ~Item_12755e0();                           // 00
    virtual void Unk_01();                             // 01
    virtual void Unk_02();                             // 02
    virtual void Unk_03();                             // 03
    virtual bool Matches(const Item_12755e0* a_other); // 04

    std::uint64_t unk08;  // 08
    std::uint64_t unk10;  // 10
    std::int64_t  key;    // 18
};
static_assert(offsetof(Item_12755e0, key) == 0x18, "Item_12755e0::key offset");

// Fixed-capacity inline list of 0x5A8-byte entries with heap fallback.
struct EntryList_12755e0
{
    // Returns the first entry pointer.
    const Element_12755e0* begin() const { return first != last ? first : inlineItems; }
    // Returns the number of entries.
    std::size_t size() const { return count; }

    const Element_12755e0* first;           // 00
    const Element_12755e0* last;            // 08
    std::uint64_t          unk10;           // 10
    std::size_t            count;           // 18
    Element_12755e0        inlineItems[1];  // 20
};
static_assert(offsetof(EntryList_12755e0, count) == 0x18, "EntryList_12755e0::count offset");
static_assert(offsetof(EntryList_12755e0, inlineItems) == 0x20, "EntryList_12755e0::inlineItems offset");

// Source record holding a primary entry at +0xED0 and an entry list at +0x1478.
struct Source_12755e0
{
    std::uint8_t      unk000[0xED0];  // 0000
    Element_12755e0   primaryEntry;   // 0ED0
    EntryList_12755e0 entries;        // 1478
};
static_assert(offsetof(Source_12755e0, primaryEntry) == 0xED0, "Source_12755e0::primaryEntry offset");
static_assert(offsetof(Source_12755e0, entries) == 0x1478, "Source_12755e0::entries offset");

// Owner holding a primary shared item at +0x110 and a sorted, deduplicated array of shared items at +0x120.
struct Owner_12755e0
{
    std::uint8_t                                                     unk00[0x110];  // 000
    std::shared_ptr<Item_12755e0>                                    primary;       // 110
    BSTArray<std::shared_ptr<Item_12755e0>, BSTArrayHeapAllocator>   items;         // 120
};
static_assert(offsetof(Owner_12755e0, primary) == 0x110, "Owner_12755e0::primary offset");
static_assert(offsetof(Owner_12755e0, items) == 0x120, "Owner_12755e0::items offset");

void                          InitBase_1279990(Owner_12755e0* a_self, const Source_12755e0* a_source);  // callee at 0x1279990
std::shared_ptr<Item_12755e0> MakeItem_12ea760(const Element_12755e0* a_entry);                         // callee at 0x12ea760

void Function12755e0(Owner_12755e0* a_self, const Source_12755e0* a_source);  // compared: 0x12755e0
