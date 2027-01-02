// Source exposure: mixed (CrashLogger layouts; the pinned image listing; the sources that the included merged header names, its siblings and symbol names among them).
// Code origin: adapted from the merged twin unmapped/support/ScatterTable_10147f0.cpp to the scrap heap and entry layout in the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x205d10 ScatterTable_205d10::~ScatterTable_205d10
// CI hash: 0x205d10 ??1ScatterTable_205d10@@QEAA@XZ
// Adapted bodies: ScatterTable_10147f0::~ScatterTable_10147f0 from this repository (unmapped/support/ScatterTable_10147f0.cpp, CC0-1.0)
#include "ScatterTable_205d10.h"

// guess: destroys every used entry, then gives the slots back to the scrap heap and resets the counts.
ScatterTable_205d10::~ScatterTable_205d10()
{
    EntryType* const pOldTable = kStorage.pTable;

    // Destroy the entries in use.
    if (pOldTable) {
        EntryType* pEntry = kStorage.pTable;
        std::uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                DestroyValue_206290(pEntry, &pEntry->Value);
                pEntry->pNext = nullptr;
            }
            ++pEntry;
        }
    }

    // Free the slots.
    if (pOldTable) {
        kStorage.pHeap->Deallocate(kStorage.pTable);
        uiSize = 0;
        uiFree = 0;
        kStorage.pTable = nullptr;
        uiLastFree = 0;
    } else {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
