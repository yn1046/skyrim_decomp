// Source exposure: mixed (merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from the merged unit named below, checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x22d5e0 Obj22d340::Function22d5e0
// Adapted bodies: Obj22d340::Function22d5e0, from Obj22d340::Expand in reconstruction/unmapped/support/Obj22d340.cpp
#include "Obj22d340_22d5e0.h"

// Adds an item to this inventory on behalf of a quest alias and marks it with that alias.
// A leveled item is first resolved at the owner's level, and each result is added in its place.
// Obj22d340 is a view of InventoryChanges. Its header calls the last two parameters source and flags: they are the quest, behind a stand-in pointer type, and the alias ID.
void Obj22d340::Function22d5e0(TESForm* form, int count, ContainerItemExtra* extra, ExtraDataList* quest, unsigned aliasID)
{
    if (!form) {
        return;
    }

    if (form->formType == kLeveledItemFormType) {
        BSScrapArray<Result> items(16);
        TESObjectREFR* ownerRef = owner;
        unsigned short level = 0;
        if (const TESNPC* npc = ActorBaseOf(ownerRef)) {
            level = npc->GetLevel();
        } else if (ownerRef) {
            level = ownerRef->GetCalcLevel(true);
        }

        // Resolve takes a 16-bit count: the sign is dropped, and a size above 32767 does not survive the conversion.
        constexpr bool usePlayerLevel = true;
        Resolve(static_cast<TESLevItem*>(form), level, static_cast<short>(std::abs(count)), items, 0, usePlayerLevel);
        for (unsigned i = 0; i < items.size; ++i) {
            Result& item = items[i];
            Function22d5e0(item.form, item.count, &item.containerItem, quest, aliasID);
        }
    } else {
        if (extra && IsEmpty(extra)) {
            extra = nullptr;
        }

        // Only an item with something to record gets an extra data list.
        List* list = nullptr;
        if (extra || quest) {
            list = new List;
            if (extra) {
                Apply(extra, list, nullptr);
            }
            if (quest) {
                // Copy is the shared name of the setter that stores the quest and the alias ID in the list.
                list->Copy(quest, aliasID);
            }
        }
        Add(form, list, count, nullptr);
    }
}
