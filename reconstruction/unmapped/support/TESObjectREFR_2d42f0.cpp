// Source exposure: mixed (pinned image listing; CrashLogger PDB names; community headers; sibling sources, cited for a resemblance only).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x2d42f0 TESObjectREFR::sub_14027A490
// CI hash: 0x2d42f0 ?sub_14027A490@TESObjectREFR@@SA_NPEBV1@_N@Z
// Adapted bodies: none
#include "TESObjectREFR_2d42f0.h"

// Returns false when a_ref is null, disabled or deleted; with a_checkState also for an actor that CheckFlag675c30 picks.
// The same source as the inline definition in skyrim_shared/world/CellReferenceTable_2cfbb0.h, which one caller expands.
bool TESObjectREFR::sub_14027A490(const TESObjectREFR* a_ref, bool a_checkState)
{
    bool result = false;
    if (a_ref && !a_ref->IsDisabled() && !a_ref->IsDeleted()) {
        if (a_checkState) {
            const TESObjectREFR* const actor = a_ref->formType1A == 0x3E ? a_ref : nullptr;
            result = actor ? !actor->CheckFlag675c30() : true;
        } else {
            result = true;
        }
    }
    return result;
}
