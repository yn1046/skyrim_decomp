// Source exposure: mixed (sibling sources, the image's run-time type information, CrashLogger PDB names and community headers through the merged units; the pinned image listing).
// Code origin: an instance of the merged CombatPathUtilities::CreateGenericPath, checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:615
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_141117850.cpp:383
// CombatPathUtilities, CreateGenericPath, apActor, arGoalData, arSearchData, arDestination: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged CombatPathUtilities_8a5bc0.h
// CombatPath, CombatPathDestinationNone, CombatPathingSearchPolicyStandard, CombatPathingGoalPolicySearchWander: EXE_RTTI; declared in the included headers
// a_speed: GUESS(low)
#pragma once

#include "CombatPathUtilities_8a5bc0.h"
#include "CombatPathingGoalPolicySearchWander_8c9eb0.h"

extern template CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicySearchWander& arGoalData, const CombatPathingSearchPolicyStandard& arSearchData,
                                                                   const CombatPathDestinationNone& arDestination, std::uint32_t a_speed);  // compared: 0x8cdfe0
