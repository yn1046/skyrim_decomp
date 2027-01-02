// Source exposure: mixed (the pinned image listing; the public Fallout 4 sibling decompilation; CrashLogger PDB names and layout; community declarations; the anonymous Fallout 4 sibling through the included array header; what the other included headers name).
// Code origin: adapted from the cited sibling body to the calls and layouts of the pinned image listing; the first draft was made from the listing alone.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: CombatGroup::AddSearchLocation, from the cited Fallout 4 sibling; CombatSearchLocation::GetScore has the steps of the merged skyrim/ai/combat/CombatInventory.h. AddUnchecked has the form of BSTArray::AddUnchecked in the merged bscore/BSTArray_ce0a20.h, which follows fo4-private@1b765c70. From the included headers, credited there: BSTArray::Add, BSTArray::DestructItems and BSTArray::Clear (bscore/BSTArray_3c39c0.h), BSWriteLockGuard (bscore/BSReadWriteLock.h, after CharmedBaryon/CommonLibSSE-NG@b93280e, MIT), Setting::GetFloat (skyrim/ai/combat/Setting.h, the same)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141020000_d_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp:129 (CombatGroup::AddSearchLocation, CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (BSTArray::Add, whose unchecked form stands in the merged bscore/BSTArray_ce0a20.h)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:37 (BSTArray::Add, through bscore/BSTArray_3c39c0.h; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 (BSTArray::DestructItems and BSTArray::Clear, through bscore/BSTArray_3c39c0.h; CC0-1.0)
// The bodies of BSTArray::Add and AddUnchecked: SIBLING(fo4-private@1b765c70, author-permission)
// The adapted body of AddSearchLocation: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// CombatGroup, searchStartedTimeStamp: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN; declared again because the merged CombatGroup_81dac0.h has an array without adding, and its CombatSearchLocation cannot be constructed
// The merged unmapped/support/FreeFunction_81db80.h calls the function Function81ec40; the name here is that of the sibling.
// AddSearchLocation, BGSWorldLocation, Point, pSpace, GetModifiedDistanceSquared, CombatSearchLocation: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0) STANDIN
// groupID, groupIndex, targets, members, detectionListener, allyKilledTimer, avoidThreathTimer, detectionDialogueTimers, updateTimer, musicThreatRatioTimer, searchState, gridMap, searchUpdateTimer, searchAreaUpdateTimer, targetToSearchFor, searchTargetLoc, searchRadius, searchLocations, searchDoors, fleeCount, fightCount, musicState, lock, AITimer, aiTimer, timer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); as in the merged skyrim/ai/combat/CombatGroup_8180a0.h
// unk50, unkC0, unkC8, unkCC, unkD0, unkD4, unk150: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AITimeStamp, timeStamp: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Actor, BSPathingLOSGridMap, CombatGroupDetectionListener, CombatMember, CombatSearchDoor, CombatTarget, TESForm: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only named
// CombatSearchLocation::GetScore: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/combat/CombatController.h
// timestamp: CRASHLOGGER_PDB(59818@2026.10.24)
// fCombatSearchLocationRadius: OBSERVED; the setting name the image stores with this object
// AddUnchecked, a_array, a_item, location, baseScore, g_currentTime324430c, a_location, a_baseScore, a_time, a_timeStamp, a_other, a_weights: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

#include "../../../bscore/BSReadWriteLock.h"
#include "../../../bscore/BSTArray_3c39c0.h"
#include "../../../gamebryo/nimain/NiPoint3_f23b90.h"
#include "Setting.h"

class BSPathingLOSGridMap;
class CombatGroupDetectionListener;
class CombatMember;
class CombatSearchDoor;
class CombatTarget;
class TESForm;

extern float   g_currentTime324430c;         // data at 0x324430c, the AI clock
extern Setting fCombatSearchLocationRadius;  // data at 0x20a3bf0

// Appends a copy of an element without testing the index, so running out of memory is not handled.
template <class T>
inline void AddUnchecked(BSTArray<T, BSTArrayHeapAllocator>& a_array, const T& a_item)
{
    const std::uint32_t index = a_array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&a_array), a_array.QAllocSize(), sizeof(T));
    new (&a_array.QBuffer()[index]) T(a_item);
}

// A moment on the AI clock.
struct AITimeStamp
{
    explicit AITimeStamp(float a_time) : timeStamp(a_time) {}

    float timeStamp;  // 00
};
static_assert(sizeof(AITimeStamp) == 0x4, "AITimeStamp size");

// A start on the AI clock and a length of time.
struct AITimer
{
    float aiTimer;  // 00
    float timer;    // 04
};
static_assert(sizeof(AITimer) == 0x8, "AITimer size");

// A place and the cell or world it lies in.
class BGSWorldLocation
{
public:
    // The square of the distance, each part of it weighted.
    float GetModifiedDistanceSquared(const BGSWorldLocation& a_other, const NiPoint3& a_weights) const;  // callee at 0x2a0fa0

    NiPoint3 Point;   // 00
    TESForm* pSpace;  // 10
};
static_assert(sizeof(BGSWorldLocation) == 0x18, "BGSWorldLocation size");

// A place where the enemy may be.
struct CombatSearchLocation
{
    CombatSearchLocation(const BGSWorldLocation& a_location, AITimeStamp a_timeStamp, float a_baseScore) :
        location(a_location), timestamp(a_timeStamp), baseScore(a_baseScore)
    {}

    // How much the place is worth searching: the base score, less one for each second since then.
    float GetScore() const
    {
        const float elapsed = g_currentTime324430c - timestamp.timeStamp;
        return baseScore - elapsed;
    }

    BGSWorldLocation location;   // 00
    AITimeStamp      timestamp;  // 18
    float            baseScore;  // 1C
};
static_assert(offsetof(CombatSearchLocation, timestamp) == 0x18, "CombatSearchLocation::timestamp offset");
static_assert(sizeof(CombatSearchLocation) == 0x20, "CombatSearchLocation size");

// The allies fighting on one side.
class CombatGroup
{
public:
    void AddSearchLocation(const BGSWorldLocation& a_location, float a_baseScore, float a_time);  // compared: 0x81ec40

    std::uint32_t                                         groupID;                      // 000
    std::uint32_t                                         groupIndex;                   // 004
    BSTArray<CombatTarget, BSTArrayHeapAllocator>         targets;                      // 008
    BSTArray<CombatMember, BSTArrayHeapAllocator>         members;                      // 020
    CombatGroupDetectionListener*                         detectionListener;            // 038
    AITimer                                               allyKilledTimer;              // 040
    AITimer                                               avoidThreathTimer;            // 048
    AITimer                                               unk50;                        // 050
    AITimer                                               detectionDialogueTimers[11];  // 058
    AITimer                                               updateTimer;                  // 0B0
    AITimer                                               musicThreatRatioTimer;        // 0B8
    AITimer                                               unkC0;                        // 0C0
    float                                                 unkC8;                        // 0C8
    float                                                 unkCC;                        // 0CC
    float                                                 unkD0;                        // 0D0
    float                                                 unkD4;                        // 0D4
    std::uint32_t                                         searchState;                  // 0D8
    BSPathingLOSGridMap*                                  gridMap;                      // 0E0
    AITimer                                               searchUpdateTimer;            // 0E8
    AITimer                                               searchAreaUpdateTimer;        // 0F0
    AITimeStamp                                           searchStartedTimeStamp;       // 0F8
    std::uint32_t                                         targetToSearchFor;            // 0FC
    BGSWorldLocation                                      searchTargetLoc;              // 100
    float                                                 searchRadius;                 // 118
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> searchLocations;              // 120
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>     searchDoors;                  // 138
    std::uint32_t                                         unk150;                       // 150
    std::uint32_t                                         fleeCount;                    // 154
    std::uint32_t                                         fightCount;                   // 158
    std::uint8_t                                          musicState;                   // 15C
    BSReadWriteLock                                       lock;                         // 160
};
static_assert(offsetof(CombatGroup, gridMap) == 0xE0, "CombatGroup::gridMap offset");
static_assert(offsetof(CombatGroup, searchTargetLoc) == 0x100, "CombatGroup::searchTargetLoc offset");
static_assert(offsetof(CombatGroup, searchLocations) == 0x120, "CombatGroup::searchLocations offset");
static_assert(offsetof(CombatGroup, lock) == 0x160, "CombatGroup::lock offset");
static_assert(sizeof(CombatGroup) == 0x168, "CombatGroup size");
