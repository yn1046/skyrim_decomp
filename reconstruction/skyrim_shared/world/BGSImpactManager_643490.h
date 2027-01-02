// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; community headers; merged headers of this repository, one of which cites CrashLogger PDB names; the pinned image listing).
// Code origin: the class follows the cited sibling file; the rest comes from the included merged header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140d10000_a_f4_mbstarray-nipoint3copy.cpp:125
// BGSImpactManager, KnockAreaEffect, ApplyActorKnockEffect, apRefObject, apActor, arSourceLocation, afMagnitude, afRadius, afRadiusSquared: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// g_processLists219e570: GUESS(low); the process lists of the game
// Actor, ActorRefPtr, NiPoint3, PlayerCharacter, ProcessLists, TESObjectREFR, g_player3230778: from the included header, labelled there
#pragma once

#include "skyrim/ai/ProcessLists_786610.h"

// What happens where things hit each other.
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius);  // compared: 0x643490

private:
    void ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSquared);
};

extern ProcessLists* g_processLists219e570;  // data at 0x219e570
