// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from the merged inline QueuedCharacter::QueueHead (bssystem/QueuedCharacter_198db0.cpp), checked against the pinned image; the sibling source below is another function with the same outline, and nothing was adapted from it
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141370000_5_o2.cpp:178
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x195830 QueueHead
// Adapted bodies: QueuedCharacter::QueueHead
#include "FreeFunction_195830.h"

// Starts loading the head of a reference as part of the parent load and hands the new load to the caller.
void QueueHead(ModelLoader* /*a_loader*/, const BSPointerHandle<TESObjectREFR>& a_handle, BSTSmartPointer<QueuedHead>& a_head, std::uint32_t a_priority, QueuedFile* a_parent)
{
    const AutoMemContext context(kHeadContext);
    const BSTSmartPointer<QueuedHead> head(new QueuedHead(a_priority, a_parent, a_handle));
    head->BeginProcessing();
    a_head = head;
}
