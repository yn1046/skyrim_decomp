// Source exposure: mixed (community headers; merged units; the executable's run-time type information; compared functions from the pinned image).
// Code origin: adapted from the merged unmapped/support/FreeFunction_405eb0.h; checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TrapTargetEntry: EXE_RTTI
// TrapTargetEntry::SendTrapHitStart, OnNotify, a_entry, a_arg, unk18, kInitialHit, flags, next, handle, material, a_trap, a_started, a_outVelocity, a_outPosition, targetHandle, target, body, velocity, position, motionType, trapHandle, trap, initialHit, hitMaterial, events, event: GUESS(low); the values of the event after the parameters of the Papyrus event OnTrapHitStart
// TrapTargetEntry::GetHitVelocityAndPosition: GUESS(low); FreeFunction_405eb0.h declares the same function on its stand-in class under a placeholder name
// TrapEntry: from TrapEntry_405e60.h, labelled there
// TESTrapHitEvent, ScriptEventSourceHolder, ObjectRefHandle, ObjectRefHandlePtr, hkpRigidBody, hkpMotion, hkVector4: from FreeFunction_405eb0.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "FreeFunction_405eb0.h"

class TrapEntry;

// What a trap remembers about one reference it touches.
class TrapTargetEntry
{
public:
    static constexpr std::uint8_t kInitialHit = 1 << 0;  // a bit of flags

    virtual ~TrapTargetEntry();                                        // 00
    virtual void OnNotify(TrapEntry* a_entry, void* a_arg);            // 01
    virtual void SendTrapHitStart(TrapEntry* a_trap, bool a_started);  // 02, compared: 0x4060e0

    // Works out how fast and where the trap hits this target.
    void GetHitVelocityAndPosition(TrapEntry* a_trap, hkVector4* a_outVelocity, hkVector4* a_outPosition);  // callee at 0x4062b0

    std::uint8_t     flags;        // 08
    std::uint8_t     unk09[0x07];  // 09
    TrapTargetEntry* next;         // 10
    void*            unk18;        // 18
    ObjectRefHandle  handle;       // 20, the target
    std::uint8_t     unk24[0x2C];  // 24
    std::uint32_t    material;     // 50
};
static_assert(offsetof(TrapTargetEntry, handle) == 0x20, "TrapTargetEntry::handle offset");
static_assert(offsetof(TrapTargetEntry, material) == 0x50, "TrapTargetEntry::material offset");
