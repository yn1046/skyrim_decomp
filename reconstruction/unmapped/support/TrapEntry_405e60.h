// Source exposure: mixed (community PDB declarations; merged units; compared functions from the pinned image).
// Code origin: original implementation based on the pinned game build.
// SPDX-License-Identifier: CC0-1.0
// TrapEntry, TrapEntry::Func2_1403A6560: CRASHLOGGER_PDB(59818@2026.10.24)
// collidable, handle, head: GUESS(low); collidable and handle as in skyrim_shared/forms/TESTrapListener_408eb0.h
// TrapTargetEntry: from TrapTargetEntry_4060e0.h, labelled there
#pragma once

#include <cstdint>
#include <cstddef>

#include "FreeFunction_405eb0.h"

class TrapTargetEntry;

// A trap and the list of the targets it touches.
class TrapEntry
{
public:
    void Func2_1403A6560(void* a_arg);  // compared: 0x405e60

    std::uint8_t     unk00[0x18];  // 00
    hkpCollidable*   collidable;   // 18
    ObjectRefHandle  handle;       // 20, the trap itself
    TrapTargetEntry* head;         // 28
};
static_assert(offsetof(TrapEntry, handle) == 0x20, "handle offset");
static_assert(offsetof(TrapEntry, head) == 0x28, "head offset");
