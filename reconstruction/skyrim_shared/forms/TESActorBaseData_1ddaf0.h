// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140140000_9_f4_mbstarray.cpp:11
// The class and its LoadGame are declared in the included TESObjectCELL_2bb860.h.
// TESActorBaseData::LoadGame, SetAllocSize: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// FactionArray, kFormContext, kBaseDataBit, kFactionsBit, kGenderChange, kSingleBytes, a_array, a_newSize, a_buf, context, wasFemale, form, count, factionRank, formID, it: GUESS(low)
#pragma once

#include <cstdint>

#include "bscore/AutoMemContext.h"
#include "bsscript/ScriptLocals_3426b0.h"
#include "skyrim_shared/saveload/BGSSaveLoadGame_617030.h"
#include "skyrim_shared/world/TESObjectCELL_2bb860.h"

using FactionArray = BSTArray<FACTION_RANK, BSTArrayHeapAllocator>;

// The context that memory for form data is allocated in.
constexpr std::uint32_t kFormContext = 0x65;

// The numbers of the change bits that tell which parts of an actor's base data a save holds.
constexpr std::uint32_t kBaseDataBit = 1;
constexpr std::uint32_t kFactionsBit = 6;

// The change flag of an actor base whose sex was changed.
constexpr std::uint32_t kGenderChange = 1 << 24;

// The element size for data that is read byte by byte, without a change of the byte order.
constexpr std::uint32_t kSingleBytes = 1;

// Makes room for a number of factions.
inline void SetAllocSize(FactionArray& a_array, std::uint32_t a_newSize)
{
    a_array.SetAllocSize(FactionArray::Functor(&a_array), a_array.QAllocSize(), a_newSize, sizeof(FACTION_RANK));
}
