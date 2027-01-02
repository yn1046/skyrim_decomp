// Source exposure: mixed (the Fallout 4 sibling; community headers; CrashLogger PDB names; the Fallout 3 sibling and the FO4 PDB through the included headers; the pinned image listing).
// Code origin: the step for one frame is adapted from the sibling body named below; layouts and offsets are checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x149edc0 BSScript::Stack::PreSave
// CI hash: 0x149edc0 ?PreSave@Stack@BSScript@@QEBAXAEAVIVMSaveLoadInterface@2@AEAVIVirtualMachine@2@@Z
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_1_f4.cpp:240
// Adapted bodies: BSScript::StackFrame::PreSave, from that file (CC0-1.0)
#include "StackFrame_149edc0.h"

// Enters the texts that this call uses into the string table before a save.
inline void BSScript::StackFrame::PreSave(IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_machine) const
{
    WritableStringTable* table = a_saveLoad.GetWritableStringTable2();
    table->AddToStringTable(owningObjectType->name);
    table->AddToStringTable(owningFunction->GetObjectTypeName());
    table->AddToStringTable(owningFunction->GetName());
    if (!owningFunction->GetIsStatic()) {
        table->AddToStringTable(owningFunction->GetStateName());
    }

    UnlinkedTypes::Function unlinked;
    if (UnlinkFunction14a1a00(owningFunction, owningObjectType, a_machine, unlinked)) {
        unlinked.AddToStringTable(table);
    }

    self.PreSave(a_saveLoad);
    const std::uint32_t page = parent.GetPageForFrame(this);
    for (std::uint32_t i = 0; i < size; ++i) {
        parent.GetStackFrameVariable(this, i, page).PreSave(a_saveLoad);
    }
}

// Enters the texts that the return value and all calls use into the string table before a save.
void BSScript::Stack::PreSave(IVMSaveLoadInterface& a_saveLoad, IVirtualMachine& a_machine) const
{
    returnValue.PreSave(a_saveLoad);
    for (const StackFrame* frame = top; frame; frame = frame->previousFrame) {
        frame->PreSave(a_saveLoad, a_machine);
    }
}
