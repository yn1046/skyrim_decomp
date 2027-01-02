// Source exposure: mixed (sibling sources, the image's run-time type information, CrashLogger PDB names and community headers through the merged units; the pinned image listing).
// Code origin: an instance of the merged CombatPathUtilities::CreateGenericPath, checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Adapted bodies: CombatPathUtilities::CreateGenericPath, in the merged header (CC0-1.0)
// 0x8cdfe0 CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>
// CI hash: 0x8cdfe0 ??$CreateGenericPath@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@VCombatPathDestinationNone@@@CombatPathUtilities@@SAPEAVCombatPath@@PEAVActor@@AEBVCombatPathingGoalPolicySearchWander@@AEBVCombatPathingSearchPolicyStandard@@AEBVCombatPathDestinationNone@@I@Z
#include "CombatPathUtilities_8cdfe0.h"

// The path on which an actor wanders about in search of a lost target.
template CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicySearchWander& arGoalData, const CombatPathingSearchPolicyStandard& arSearchData,
                                                            const CombatPathDestinationNone& arDestination, std::uint32_t a_speed);
