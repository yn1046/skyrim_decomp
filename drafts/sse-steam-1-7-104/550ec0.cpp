// Near miss: 84.4% | register-schedule
// Source exposure: mixed (community headers; the public Fallout 4 sibling decompilation; the pinned image listing; through the included headers, CrashLogger PDB names, sibling symbol-file names and the executable's run-time type information).
// Code origin: adapted from the cited sibling bodies and checked against the pinned image listing; names are labelled in the header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x550ec0 BSAnimationGraphManager::ForEachAnimationGraph
// Adapted bodies: the template member of the header, from the sibling file below (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140ec0000_e_f4.cpp:545
#include "include/550ec0/BSAnimationGraphManager_550ec0.h"

// The walk for the question whether an event keeps animations in step.
template void BSAnimationGraphManager::ForEachAnimationGraph<AnimationSystemUtils::VisithkbGraphFunctor<IsSyncAnimEventFunctor550ec0>>(
    AnimationSystemUtils::VisithkbGraphFunctor<IsSyncAnimEventFunctor550ec0>& arFunctor);
