// Source exposure: mixed (the pinned image listing; through bscore/BSTScatterTable.h and bscore/BSFixedStringCS_14dd760.h, sibling game-code names, sibling symbol data and community headers).
// Code origin: original reconstruction from the pinned image listing; the table is the merged template bscore/BSTScatterTable.h
// SPDX-License-Identifier: CC0-1.0
// BSTSet_550ec0, BSTSet_550ec0::Find, ScatterTableSetTraits, unk00, table, arKey, arStored, hash, pTable, pEntry, bFound: GUESS(low)
// KeysEqual, arLeft, arRight: GUESS(low); the overload that the included table has for BSFixedString, for the string type derived from it
// BSTScatterTable, ScatterTableEntry, ScatterTableCRCHash, ScatterTableHeapStorage, SetValue, HashOf, BSFixedStringCS, value, KeyType, ValueType, EntryType, HashPolicy, StorageType: from the included headers, labelled there
#pragma once

#include <cstdint>

#include "../../../../reconstruction/bscore/BSFixedStringCS_14dd760.h"
#include "../../../../reconstruction/bscore/BSTScatterTable.h"

// Equal pooled strings share one text, so the handles are compared.
inline bool KeysEqual(const BSFixedStringCS& arLeft, const BSFixedStringCS& arRight)
{
    return arLeft.value == arRight.value;
}

// The types of a table that holds keys only, in one block on the game heap.
template <class K>
struct ScatterTableSetTraits
{
    typedef K                                  KeyType;
    typedef SetValue                           ValueType;
    typedef ScatterTableEntry<K, SetValue>     EntryType;
    typedef ScatterTableCRCHash<K>             HashPolicy;
    typedef ScatterTableHeapStorage<EntryType> StorageType;
};

// A set of keys: eight bytes of its own, then the table, like the map of bscore/BSTHashMap_3d5c70.h. The address in its name keeps it apart
// from the merged BSTSet of bsscript/SkyrimVM_9da820.h, whose table is private.
template <class K>
class BSTSet_550ec0
{
public:
    typedef BSTScatterTable<ScatterTableSetTraits<K>> Table;
    typedef typename Table::EntryType                 EntryType;

    // Looks a key up; hands the stored key out when it is there.
    bool Find(const K& arKey, K& arStored) const
    {
        const std::uint32_t    hash = Table::HashOf(arKey);
        const EntryType* const pTable = table.kStorage.pTable;
        bool                   bFound = false;
        if (pTable) {
            const EntryType* pEntry = &pTable[hash & (table.uiSize - 1)];
            if (pEntry->pNext) {
                do {
                    if (KeysEqual(pEntry->GetKey(), arKey)) {
                        arStored = pEntry->GetKey();
                        bFound = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != table.pSentinel);
            }
        }
        return bFound;
    }

    std::uint64_t unk00;  // 00
    Table         table;  // 08
};
static_assert(sizeof(BSTSet_550ec0<std::uint64_t>) == 0x30, "BSTSet_550ec0 size");
