// Source exposure: mixed (CrashLogger layouts; the pinned image listing; the sources that the included merged header names, its siblings and symbol names among them).
// Code origin: adapted from the merged twin unmapped/support/ScatterTable_10147f0.cpp to the scrap heap and entry layout in the pinned image listing; the table itself is the merged template in bscore/BSTScatterTable.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTScatterTable, ScrapHeap, ScrapHeap::Deallocate and the members of the table and its entries: declared in the included headers, labelled there
// ScatterTable_205d10, Contains, DestroyValue_206290, g_sentinel2079388, a_manager, a_reserved, a_key, a_entry, a_value: GUESS(low) STANDIN
// GetThreadScrapHeap: CRASHLOGGER_PDB(59818@2026.10.24); there a member of the memory manager without the second argument
#pragma once

#include <cstddef>
#include <cstdint>

#include "ScatterTableTraits_2059c0.h"

// The end mark of the chains. Only its address is used.
extern ScatterTableTraits_2059c0::EntryType g_sentinel2079388;  // data at 0x2079388

// guess: destroys the value of an entry; a flag needs nothing.
// noexcept: the exception data of the destructor marks it as one that may not throw, and its address map begins only
// at the later call that frees the slots; without this specifier the map begins here. The callee is an empty function
// (unmapped/leaves/Leaf206290).
void DestroyValue_206290(ScatterTableTraits_2059c0::EntryType* a_entry, bool* a_value) noexcept;  // callee at 0x206290

// The scrap heap of the running thread.
ScrapHeap* GetThreadScrapHeap(MemoryManager* a_manager, std::uint32_t a_reserved);  // callee at 0xcdd7e0

// A hash table from a 32-bit number to a flag whose slots come from a scrap heap.
class ScatterTable_205d10 : public BSTScatterTable<ScatterTableTraits_2059c0>
{
public:
    // Starts without slots, for the scrap heap of the running thread.
    ScatterTable_205d10()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pSentinel = &g_sentinel2079388;
        kStorage.pHeap = GetThreadScrapHeap(&MemoryManager::Instance(), 0);
        kStorage.pTable = nullptr;
    }

    ~ScatterTable_205d10();  // compared: 0x205d10

    // Whether the table holds the key.
    bool Contains(const KeyType& a_key) const
    {
        const std::uint32_t hash = HashOf(a_key);
        if (const EntryType* const entries = kStorage.pTable) {
            const EntryType* entry = &entries[hash & (uiSize - 1)];
            if (entry->pNext) {
                do {
                    if (KeysEqual(entry->GetKey(), a_key)) {
                        return true;
                    }
                    entry = entry->pNext;
                } while (entry != pSentinel);
            }
        }
        return false;
    }
};
static_assert(sizeof(ScatterTable_205d10) == 0x28, "ScatterTable_205d10 size");
