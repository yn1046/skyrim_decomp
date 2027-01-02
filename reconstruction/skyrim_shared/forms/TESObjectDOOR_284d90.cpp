// Source exposure: mixed (the public Fallout 4 sibling decompilation; community headers; the pinned image listing; through bscore/BSScrapArray_109bec0.h also CrashLogger PDB names and run-time type information).
// Code origin: adapted from the cited sibling body and checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140330000_f_f4.cpp:273
// 0x284d90 TESObjectDOOR::FindRandomTeleportTarget
// CI hash: 0x284d90 ?FindRandomTeleportTarget@TESObjectDOOR@@QEAAPEAVTESObjectREFR@@PEAV2@0@Z
// Adapted bodies: TESObjectDOOR::FindRandomTeleportTarget follows the cited function of momusdigital/f4_decomp@ac7151ed (CC0-1.0)
// kNoSpace: GUESS(low)
#include "TESObjectDOOR_284d90.h"

// No place in the list of spaces.
constexpr std::uint32_t kNoSpace = 0xFFFFFFFF;

// Picks the door that a_startDoor leads to this time. Tries the spaces that this door can lead to in random order, each of
// them once, until one has a door back to the space of a_startDoor. The space of the last time is passed over.
// The second parameter is not used.
TESObjectREFR* TESObjectDOOR::FindRandomTeleportTarget(TESObjectREFR* a_startDoor, TESObjectREFR*)
{
    TESObjectREFR* target = nullptr;
    TESObjectREFR* backup = nullptr;
    if (a_startDoor) {
        TESForm* space = a_startDoor->GetWorldSpace();
        if (!space) {
            TESObjectCELL* const cell = a_startDoor->parentCell;
            if (cell && cell->IsInterior()) {
                space = cell;
            }
        }
        if (space) {
            BSScrapArray<bool> checked(randomTeleports._size);
            // BUG: original clears only the elements the array counts, and a new array counts none: the marks start with
            // whatever the storage held.
            for (std::uint32_t i = 0; i < checked._size; ++i) {
                checked[i] = false;
            }

            std::uint32_t       tries = 0;
            const std::uint32_t count = randomTeleports._size;
            std::uint32_t       index = kNoSpace;
            std::uint32_t       backupIndex = kNoSpace;
            const std::uint32_t lastSpace = g_player3230778->GetLastSpaceForDoor(this);
            while (tries < count && !target) {
                ++tries;
                index = BSRandom::UnsignedInt(0xFFFFFFFF) % count;
                while (checked[index]) {
                    index = BSRandom::UnsignedInt(0xFFFFFFFF) % count;
                }
                target = TESObjectCELL::PickRandomTeleportDoorInSpace(randomTeleports[index], space, &backup);
                if (backup && backupIndex == kNoSpace) {
                    backupIndex = index;
                }
                if (target && index == lastSpace) {
                    backup = target;
                    backupIndex = index;
                    target = nullptr;
                }
                checked[index] = true;
            }
            if (index != kNoSpace) {
                g_player3230778->SetLastSpaceForDoor(this, static_cast<std::uint8_t>(index));
            }
        }
    }
    return target;
}
