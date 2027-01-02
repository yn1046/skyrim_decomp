// Source exposure: mixed (the executable's run-time type information, community headers, sibling game-code names and bodies, 2013 map names and CrashLogger PDB names through bscore/BSTArray_ce0a20.h, labelled there; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the array comes from bscore/BSTArray_ce0a20.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: none in this file; array methods come from bscore/BSTArray_ce0a20.h, labelled there.
// 0x12755e0 Function12755e0
// CI hash: 0x12755e0 ?Function12755e0@@YAXPEAUOwner_12755e0@@PEBUSource_12755e0@@@Z
// count, entry, uniqueItems, end, item, found, existing, a_lhs, a_rhs: GUESS(low)
#include "FreeFunction_12755e0.h"

// Initializes a_self from a_source, builds a deduplicated and sorted item list, and appends each item to a_self->items.
void Function12755e0(Owner_12755e0* a_self, const Source_12755e0* a_source)
{
    InitBase_1279990(a_self, a_source);
    a_self->primary = MakeItem_12ea760(&a_source->primaryEntry);

    const std::size_t                          count = a_source->entries.size();
    const Element_12755e0*                     entry = a_source->entries.begin();
    std::vector<std::shared_ptr<Item_12755e0>> uniqueItems;
    const Element_12755e0* const               end = entry + count;
    for (; entry != end; ++entry) {
        std::shared_ptr<Item_12755e0> item = MakeItem_12ea760(entry);
        bool                          found = false;
        for (const std::shared_ptr<Item_12755e0>& existing : uniqueItems) {
            if (existing->Matches(item.get())) {
                found = true;
                break;
            }
        }
        if (!found) {
            uniqueItems.push_back(item);
        }
    }

    std::sort(uniqueItems.begin(), uniqueItems.end(), [](std::shared_ptr<Item_12755e0> a_lhs, std::shared_ptr<Item_12755e0> a_rhs) {
        return a_lhs->key < a_rhs->key;
    });
    for (const std::shared_ptr<Item_12755e0>& item : uniqueItems) {
        a_self->items.Add(item);
    }
}
