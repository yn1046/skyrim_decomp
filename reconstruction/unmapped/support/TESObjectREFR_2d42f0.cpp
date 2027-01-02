// Source exposure: mixed (pinned image listing; CrashLogger PDB names; community headers; sibling sources, cited for a resemblance only).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x2d42f0 TESObjectREFR::sub_14027A490
// CI hash: 0x2d42f0 ?sub_14027A490@TESObjectREFR@@SA_NPEBV1@_N@Z
// Adapted bodies: none
#include "TESObjectREFR_2d42f0.h"

// Returns false when a_ref is null, disabled or deleted; with a_checkState also for an actor that Function675c30 picks.
// The same source, line for line, as the inline definition in skyrim_shared/world/CellReferenceTable_2cfbb0.h, which one caller expands.
bool TESObjectREFR::sub_14027A490(const TESObjectREFR* a_ref, bool a_checkState)
{
    bool result = false;
    if (a_ref && !a_ref->IsDisabled() && !a_ref->IsDeleted()) {
        if (a_checkState) {
            const Actor* const actor = a_ref->formType == kFormTypeActorCharacter ? static_cast<const Actor*>(a_ref) : nullptr;
            result = actor ? !actor->Function675c30() : true;
        } else {
            result = true;
        }
    }
    return result;
}
