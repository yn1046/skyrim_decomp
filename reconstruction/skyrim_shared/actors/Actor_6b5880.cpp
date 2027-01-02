// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; symbol names of the 2013 map through bsscript/Actor_6ad970.h; the pinned image listing).
// Code origin: adapted from this project's merged 0x6ae740 (skyrim_shared/actors/Character_6ae740.h), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x6b5880 Actor::DoGetCurrentMaxSpeeds
// Adapted bodies: none of its own; Actor::FindMaxSpeeds, the body of the merged 0x6ae740, comes from the included Character_6ae740.h
#include "Actor_6b5880.h"

// Tells the movement system how fast the actor may move in each direction: the speeds cached in its process, or else
// those found anew from its animations, its race or the defaults. Returns false when there are none.
bool Actor::DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const
{
    bool found = currentProcess && currentProcess->GetCachedMovementSpeeds(arSpeeds);
    if (!found) {
        found = FindMaxSpeeds(arSpeeds);
    }
    return found;
}
