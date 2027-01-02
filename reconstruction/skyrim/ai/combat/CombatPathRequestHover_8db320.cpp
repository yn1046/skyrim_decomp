// Source exposure: mixed (merged units; the pinned image listing and its run-time type information; through the included headers: sibling sources, CrashLogger PDB names, 2013 map names, community headers).
// Code origin: original reconstruction, checked against the pinned image; the array and its copy loop come from the included headers.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x8db320 CombatPathRequestHover::CombatPathRequestHover
// Adapted bodies: BSTArray::Add and BSTArray::ConstructItems, which copying the goals runs; both stand in the included bscore/BSTArray_ce0a20.h
// BSTArray::Add, BSTArray::ConstructItems: SIBLING(fo4-private@1b765c70, author-permission)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:427
#include "CombatPathRequestHover_8db320.h"

// Starts the request of a path that hovers over the given goals. It keeps its own copy of them, because the caller's array is short-lived.
CombatPathRequestHover::CombatPathRequestHover(const BSTArray<BSPathingGoal, BSScrapArrayAllocator>& a_goals) :
    goals(a_goals)
{
}
