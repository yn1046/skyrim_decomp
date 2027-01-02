// Source exposure: mixed (the pinned image listing and its run-time type information and Havok reflection data; through the included headers, community declarations, CrashLogger names and the Fallout 4 and other sibling sources).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers; the loop is the one inlined as Instance_550580::Current in unmapped/support/FreeFunction_550580.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BGSSynchronizedAnimationInstance::GetLeadCharacter has the steps of Instance_550580::Current in unmapped/support/FreeFunction_550580.h
// BGSSynchronizedAnimationInstance: EXE_RTTI STANDIN; the owner is inferred from the layout the merged units of the class share
// BGSSynchronizedAnimationInstance::GetLeadCharacter, BGSSynchronizedAnimationInstance::lock, unk18, records: GUESS(low)
// SyncRecord54d580, participant, generator, unk10: GUESS(low) STANDIN; that the record points at a clip generator follows unmapped/support/BGSSynchronizedAnimationInstance54d400.h
// lead, none, guard, it, record: GUESS(low)
// BSSynchronizedClipGenerator, hkReferencedObject: from bshavok/BSSynchronizedClipGenerator_bb04f0.h, labelled there; the reflection data calls the member at 0x6C the lead character flag
// ObjectRefHandle: from skyrim/ai/BSPointerHandleManagerInterface.h, labelled there; BSReadWriteLock, BSReadLockGuard: from bscore/BSReadWriteLock.h, labelled there
// BSTArray, BSTArrayIterator, BSTSmallArrayHeapAllocator, Begin, End: from bscore/BSTArray_ce0a20.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/BSReadWriteLock.h"
#include "../../bscore/BSTArray_ce0a20.h"
#include "../../bshavok/BSSynchronizedClipGenerator_bb04f0.h"
#include "../../skyrim/ai/BSPointerHandleManagerInterface.h"

// One participant of the synchronized animation.
struct SyncRecord54d580
{
    ObjectRefHandle              participant;  // 00
    BSSynchronizedClipGenerator* generator;    // 08
    std::uint64_t                unk10;        // 10
};
static_assert(offsetof(SyncRecord54d580, generator) == 0x08, "SyncRecord54d580::generator offset");
static_assert(sizeof(SyncRecord54d580) == 0x18, "SyncRecord54d580 size");

// An animation that several characters play together. Declared again because this view needs typed handles and generators in its records,
// which FreeFunction_550580.h, BGSSynchronizedAnimationInstance54d400.h, BGSSynchronizedAnimationInstance_54d4c0.h and
// BGSSynchronizedAnimationInstance_54e8c0.h leave as plain numbers or stand-ins.
class BGSSynchronizedAnimationInstance : public hkReferencedObject
{
public:
    ObjectRefHandle GetLeadCharacter();  // compared: 0x54d580

    BSReadWriteLock                                                                      lock;     // 10
    std::uint64_t                                                                        unk18;    // 18
    BSTArray<SyncRecord54d580, BSTSmallArrayHeapAllocator<3 * sizeof(SyncRecord54d580)>> records;  // 20
};
static_assert(offsetof(BGSSynchronizedAnimationInstance, lock) == 0x10, "BGSSynchronizedAnimationInstance::lock offset");
static_assert(offsetof(BGSSynchronizedAnimationInstance, records) == 0x20, "BGSSynchronizedAnimationInstance::records offset");
