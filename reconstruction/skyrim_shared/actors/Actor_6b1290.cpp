// Source exposure: mixed (community headers; merged units; CrashLogger PDB names; the executable's run-time type information; the Fallout 4 sibling decompilation, only through the included header; the pinned image listing).
// Code origin: original reconstruction, checked against the pinned image; names as labelled in the header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x6b1290 Actor::PostChangeAnimationManager
// Adapted bodies: none
#include "Actor_6b1290.h"

// When an actor is left without animation graphs, removes its listeners from the old active graph and tells its process.
void Actor::PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager>& a_newManager, const BSTSmartPointer<BSAnimationGraphManager>& a_oldManager)
{
    TESObjectREFR::PostChangeAnimationManager(a_newManager, a_oldManager);
    if (!a_newManager && a_oldManager) {
        RemoveAnimEventSinksVisitor visitor(this);
        a_oldManager->VisitActiveGraph(visitor);
        if (currentProcess) {
            currentProcess->OnAnimationGraphsRemoved();
        }
    }
}
