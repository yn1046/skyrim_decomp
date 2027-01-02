// Source exposure: mixed (the pinned image listing; the sources of the included header: community declarations, CrashLogger PDB names, run-time type information, sibling sources).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x23c830 InventoryChanges::Function23c830
// CI hash: 0x23c830 ?Function23c830@InventoryChanges@@QEAAXXZ
// entryNode, entry, extraNode, extra: GUESS(low)
#include "InventoryChanges_23c830.h"

// Takes the stacks that came from a levelled list out of the inventory, and the entries that are left with nothing.
void InventoryChanges::Function23c830()
{
    if (owner) {
        owner->AddChange(kLeveledInventory);
    }

    // An empty list is one node with neither an entry nor a next node. A node that has lost only its entry ends the walk too.
    BSSimpleList<InventoryEntryData*>* entryNode = entryList;
    while (entryNode && !entryNode->IsEmpty()) {
        InventoryEntryData* const entry = entryNode->m_item;
        if (!entry) {
            break;
        }

        // A node without a stack ends the list.
        BSSimpleList<ExtraDataList*>* extraNode = entry->extraLists;
        while (extraNode) {
            ExtraDataList* const extra = extraNode->m_item;
            if (extra) {
                if (extra->GetLeveledItem()) {
                    extra->Function16eca0();
                    entry->SetCountDelta(entry->GetCountDelta() - extra->GetCount());
                    extraNode->Remove(extra, nullptr, nullptr);
                    delete extra;
                    extraNode = entry->extraLists;
                } else {
                    extraNode = extraNode->m_pkNext;
                }
            } else {
                extraNode = nullptr;
            }
        }

        if (entry->extraLists && entry->extraLists->IsEmpty() && entry->countDelta == 0) {
            entryList->Remove(entry, nullptr, nullptr);
            delete entry;
            entryNode = entryList;
        } else {
            entryNode = entryNode->m_pkNext;
        }
    }
}
