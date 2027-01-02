// Source exposure: mixed (the pinned image listing; community declarations; 2013 symbol map names; through the included headers, CrashLogger names, type information and the Fallout 4, Fallout 3, New Vegas and fo4-private sibling sources named there).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: TESObjectWEAP::IsPlayable follows TESObjectWEAP::Data::IsPlayable of the merged skyrim_shared/actors/Character_68ac70.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403f9830.cpp:174 resembles ExtraDataList::operator new (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x913480 ContainerMenu::Function913480
#include "ContainerMenu_913480.h"

// Adds one item for a reference to the list of the menu, with the health of the reference, unless the reference is deleted or disabled or the
// player may not have such an object.
void ContainerMenu::Function913480(const NiPointer<TESObjectREFR>& a_ref)
{
    const bool            takeable = IsTakeable(a_ref);
    TESBoundObject* const object = a_ref->objectReference;
    if (takeable && CanBeListed(object)) {
        AutoMemContext            context(kMenuMemoryContext);
        InventoryEntryData* const entry = new InventoryEntryData(object, 1);
        if (!entry->FirstExtraList()) {
            entry->extraLists->AddHead(new ExtraDataList);
        }
        entry->FirstExtraList()->Function166140(a_ref);
        entry->FirstExtraList()->SetHealth(a_ref->Function2ffba0());
        itemList->Function904df0(entry, g_containerHandle3256180);
    }
}
