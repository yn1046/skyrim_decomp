// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; the sources of CellReferenceTable_2ceac0.h, sibling declarations among them, labelled there).
// Code origin: written from the pinned image listing; the walk over the table is the template of CellReferenceTable_2ceac0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x2cfbb0 CellReferenceTable::ForEachImpl<CellReferenceTable::Shim<Reference3DUpdater2cfbb0>>
// CI hash: 0x2cfbb0 ??$ForEachImpl@V?$Shim@VReference3DUpdater2cfbb0@@@CellReferenceTable@@@CellReferenceTable@@QEBA?AW4ForEachResult@BSContainer@@AEAV?$Shim@VReference3DUpdater2cfbb0@@@0@@Z
// Adapted bodies: none
#include "CellReferenceTable_2cfbb0.h"

// Unloads the model of a reference that should not show one, and queues the model of a reference that should; marker
// objects are left alone.
inline BSContainer::ForEachResult Reference3DUpdater2cfbb0::operator()(NiPointer<TESObjectREFR> a_ref) const
{
    if (a_ref) {
        const TESBoundObject* const base = a_ref->data.objectReference;
        if (base != g_multiBoundBase31df250 && base != g_multiBoundBase31df240 && base != g_static31df258) {
            if (a_ref->Get3D2() && !a_ref->Function2e4a20()) {
                if (!TESObjectREFR::sub_14027A490(a_ref.get(), checkState)) {
                    a_ref->Function17fcd0(0, false);
                }
            } else if (TESObjectREFR::sub_14027A490(a_ref.get(), checkState)) {
                if (!unk08 || a_ref->Function2e9e40()) {
                    g_modelLoader219e5e8->QueueReference(a_ref.get(), priority, true);
                }
            }
        }
    }
    return BSContainer::ForEachResult::kContinue;
}

template BSContainer::ForEachResult CellReferenceTable::ForEachImpl<CellReferenceTable::Shim<Reference3DUpdater2cfbb0>>(CellReferenceTable::Shim<Reference3DUpdater2cfbb0>& a_visit) const;
