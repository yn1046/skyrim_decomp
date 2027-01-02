// Source exposure: mixed (the pinned image listing and its run-time type information and Havok reflection data; through the included headers, community declarations, CrashLogger names and the Fallout 4 and other sibling sources).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers; the loop is the one inlined as Instance_550580::Current in unmapped/support/FreeFunction_550580.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x54d580 BGSSynchronizedAnimationInstance::GetLeadCharacter
// Adapted bodies: BGSSynchronizedAnimationInstance::GetLeadCharacter has the steps of Instance_550580::Current in unmapped/support/FreeFunction_550580.h
#include "BGSSynchronizedAnimationInstance_54d580.h"

// Under the read lock, looks for the first record whose generator has the flag of the lead character and returns the handle of its participant.
// A record with an empty handle does not end the search; without a result the empty handle is returned.
ObjectRefHandle BGSSynchronizedAnimationInstance::GetLeadCharacter()
{
    BSReadLockGuard       guard(lock);
    ObjectRefHandle       lead;
    const ObjectRefHandle none;
    for (BSTArrayIterator<SyncRecord54d580> it = records.Begin(); it != records.End() && lead == none; ++it) {
        const SyncRecord54d580& record = *it;
        if (record.generator && record.generator->unk6C) {
            lead = record.participant;
        }
    }
    return lead;
}
