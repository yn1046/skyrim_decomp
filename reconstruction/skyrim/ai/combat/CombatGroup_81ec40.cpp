// Source exposure: mixed (the pinned image listing; the public Fallout 4 sibling decompilation; CrashLogger PDB names and layout; community declarations; the anonymous Fallout 4 sibling through the included array header; what the other included headers name).
// Code origin: adapted from the cited sibling body to the calls and layouts of the pinned image listing; the first draft was made from the listing alone. Names as labelled in the header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141020000_d_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3.cpp:129 (CombatGroup::AddSearchLocation, CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (BSTArray::Add, whose unchecked form stands in the merged bscore/BSTArray_ce0a20.h)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:37 (BSTArray::Add, through bscore/BSTArray_3c39c0.h; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 (BSTArray::DestructItems and BSTArray::Clear, through bscore/BSTArray_3c39c0.h; CC0-1.0)
// The bodies of BSTArray::Add and AddUnchecked: SIBLING(fo4-private@1b765c70, author-permission)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x81ec40 CombatGroup::AddSearchLocation
// CI hash: 0x81ec40 ?AddSearchLocation@CombatGroup@@QEAAXAEBVBGSWorldLocation@@MM@Z
// Adapted bodies: CombatGroup::AddSearchLocation, from the cited Fallout 4 sibling; CombatSearchLocation::GetScore has the steps of the merged skyrim/ai/combat/CombatInventory.h. AddUnchecked has the form of BSTArray::AddUnchecked in the merged bscore/BSTArray_ce0a20.h, which follows fo4-private@1b765c70. From the included headers, credited there: BSTArray::Add, BSTArray::DestructItems and BSTArray::Clear (bscore/BSTArray_3c39c0.h), BSWriteLockGuard (bscore/BSReadWriteLock.h, after CharmedBaryon/CommonLibSSE-NG@b93280e, MIT), Setting::GetFloat (skyrim/ai/combat/Setting.h, the same)
#include "CombatGroup_81ec40.h"

#include <cfloat>

// Notes a place to search. Places near it that are worth less by now are given up; when one of them is worth as much, nothing is noted.
void CombatGroup::AddSearchLocation(const BGSWorldLocation& a_location, float a_baseScore, float a_time)
{
    constexpr float kHeightWeight = 0.25f;
    constexpr float kGivenUp = -1.0f;

    const BSWriteLockGuard guard(lock);
    const NiPoint3         weights(1.0f, 1.0f, kHeightWeight);
    BSScrapArray<std::uint32_t> replaced;
    bool                        worthNoting = true;
    for (std::uint32_t i = 0; i < searchLocations.QSize(); ++i) {
        const CombatSearchLocation& entry = searchLocations[i];
        if (entry.baseScore <= 0.0f) {
            continue;
        }
        const float radius = fCombatSearchLocationRadius.GetFloat();
        if (entry.location.GetModifiedDistanceSquared(a_location, weights) >= radius * radius) {
            continue;
        }
        if (entry.GetScore() >= a_baseScore) {
            worthNoting = false;
            break;
        }
        replaced.Add(i);
    }

    if (worthNoting) {
        // Without a time of its own the place counts from now.
        if (!(a_time > -FLT_MAX)) {
            a_time = g_currentTime324430c;
        }
        AddUnchecked(searchLocations, CombatSearchLocation(a_location, AITimeStamp(a_time), a_baseScore));
        for (std::uint32_t i = 0; i < replaced.QSize(); ++i) {
            searchLocations[replaced[i]].baseScore = kGivenUp;
        }
    }
}
