// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_1_f4.cpp:80
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_4_o2.cpp:50
// 0x149cc60 BSScript::PreSave
// Adapted bodies: PreSave, Stack::GetPageForFrame, Stack::GetStackFrameVariable
#include "FreeFunction_149cc60.h"

// Before a save, enters every string that a running script function needs into the save's string table:
// the names of its script, function and state, those its code uses, and the strings in its variables.
void BSScript::PreSave(const StackFrame& a_frame, IVMSaveLoadInterface& a_saveLoad, const IVirtualMachine& a_vm)
{
    WritableStringTable& table = a_saveLoad.GetWritableStringTable2();
    table.AddToStringTable(a_frame.owningObjectType->name);
    table.AddToStringTable(a_frame.owningFunction->GetObjectTypeName());
    table.AddToStringTable(a_frame.owningFunction->GetName());
    if (!a_frame.owningFunction->GetIsStatic()) {
        table.AddToStringTable(a_frame.owningFunction->GetStateName());
    }

    UnlinkedFunction unlinked;
    if (BuildUnlinkedFunction(a_frame.owningFunction, a_frame.owningObjectType, a_vm, unlinked)) {
        unlinked.CollectStrings(table);
    }

    a_frame.self.PreSave(a_saveLoad);
    const std::uint32_t framePage = a_frame.parent->GetPageForFrame(&a_frame);
    for (std::uint32_t i = 0; i < a_frame.size; ++i) {
        a_frame.parent->GetStackFrameVariable(&a_frame, i, framePage).PreSave(a_saveLoad);
    }
}
