// Source exposure: mixed (the Fallout 4 sibling; community headers; CrashLogger PDB names; the Fallout 3 sibling and the FO4 PDB through the included headers; the pinned image listing).
// Code origin: adapted from the sibling body named below; layouts and offsets are checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x14a1bf0 BSScript::StackFrame::Clear
// CI hash: 0x14a1bf0 ?Clear@StackFrame@BSScript@@QEAAXXZ
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142700000_9_f4.cpp:238
// Adapted bodies: BSScript::StackFrame::Clear, from that file (CC0-1.0)
#include "StackFrame_14a1bf0.h"

// Lets go of the function and its type and sets the object and all variables to none.
void BSScript::StackFrame::Clear()
{
    AutoMemContext context(kScriptContext);
    owningFunction.Set(nullptr);
    owningObjectType.Set(nullptr);
    self = NoneVariable();
    const std::uint32_t page = parent.GetPageForFrame(this);
    for (std::uint32_t i = 0; i < size; ++i) {
        parent.GetStackFrameVariable(this, i, page) = NoneVariable();
    }
}
