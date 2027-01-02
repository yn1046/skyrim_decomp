// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; the sources of CellReferenceTable_2ceac0.h, sibling declarations among them, labelled there).
// Code origin: written from the pinned image listing; the walk over the table is the template of CellReferenceTable_2ceac0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// CellReferenceTable, TESObjectREFR, TESBoundObject, FormType, NiPointer, BSContainer: from the included headers, labelled there
// kFormTypeActorCharacter: from CellReferenceTable_2cf9d0.h, labelled there
// Actor: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial view with what is used here
// Actor::Function675c30: GUESS(low); as in the merged skyrim_shared/actors/Actor_675c30.h
// ModelLoader, ModelLoader::QueueReference, IO_TASK_PRIORITY: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim_shared/actors/Actor_675e50.h; the type is declared only
// g_modelLoader219e5e8, a_priority, a_allowQueueing: GUESS(low); as in the merged skyrim_shared/actors/Actor_675e50.h
// g_multiBoundBase31df250, g_multiBoundBase31df240: GUESS(low); the names of the merged skyrim_shared/world/TESWorldSpace_30efb0.h
// g_static31df258: GUESS(low); the name of the merged unmapped/support/TESDataHandler_1b72e0.h, which makes it a marker object with the form ID 0x20
// Reference3DUpdater2cfbb0, checkState, unk08, priority, a_ref, a_checkState, actor, result, base: GUESS(low) STANDIN; the visitor has no name in any source
#pragma once

#include <cstdint>

#include "CellReferenceTable_2ceac0.h"
#include "CellReferenceTable_2cf9d0.h"

enum IO_TASK_PRIORITY : std::int32_t;

class Actor : public TESObjectREFR
{
public:
    bool Function675c30() const;  // callee at 0x675c30
};

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* a_ref, IO_TASK_PRIORITY a_priority, bool a_allowQueueing);  // callee at 0x195c90
};

extern ModelLoader* g_modelLoader219e5e8;  // data at 0x219e5e8

// Three base objects whose references the visitor leaves out.
extern TESBoundObject* g_multiBoundBase31df250;  // data at 0x31df250
extern TESBoundObject* g_multiBoundBase31df240;  // data at 0x31df240
extern TESBoundObject* g_static31df258;          // data at 0x31df258

// Returns false when a_ref is null, disabled or deleted; with a_checkState also for an actor that Function675c30 picks.
// Own body at 0x2d42f0, compared by the merged unmapped/support/TESObjectREFR_2d42f0.cpp, which has the same source.
// The image calls it from one branch of the visitor below and expands it in the other.
inline bool TESObjectREFR::sub_14027A490(const TESObjectREFR* a_ref, bool a_checkState)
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

// Takes the 3D from the references of a cell that may not have it, and queues the model of those that lack it.
class Reference3DUpdater2cfbb0
{
public:
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> a_ref) const;

    const bool&             checkState;  // 00; handed on to TESObjectREFR::sub_14027A490
    const bool&             unk08;       // 08; when set, only references that Function2e9e40 picks are queued
    const IO_TASK_PRIORITY& priority;    // 10
};
