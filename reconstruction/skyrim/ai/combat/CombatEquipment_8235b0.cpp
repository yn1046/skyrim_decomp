// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; only the array member that it calls is adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141030000_a_o2.cpp:981 (an array clear for another element type)
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x8235b0 CombatEquipment::Clear
// Adapted bodies: BSTArray::Clear, in skyrim_shared/actors/Character_3b9a20.h
#include "CombatEquipment_8235b0.h"

// Empties a set of items chosen for combat and resets its slot, ranges and score, so that a new set can be chosen.
void CombatEquipment::Clear()
{
    items.Clear();
    slot = 0;
    maxRange = 0.0f;
    optimalRange = gCombatEquipmentDefaultRange;
    minRange = gCombatEquipmentDefaultRange;
    score = 0.0f;
}
