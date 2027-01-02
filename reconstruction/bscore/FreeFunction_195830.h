// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; CrashLogger PDB names; the pinned image listing).
// Code origin: declarations from the merged headers included below; checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// QueueHead: GUESS(low); the name as in the merged bssystem/QueuedCharacter_198db0.cpp
// a_loader, a_handle, a_head, a_priority, a_parent: GUESS(low)
// ModelLoader: from bscore/ModelLoader.h, labelled there; declared only
#pragma once

#include "bssystem/QueuedCharacter_198db0.h"

class ModelLoader;

// Starts loading the head of a reference as part of the parent load and hands the new load to the caller. The loader is passed but not used.
// Probably a member of ModelLoader. It stands here because bscore/ModelLoader.h is also used with a BSTSmartPointer of two parameters.
void QueueHead(ModelLoader* a_loader, const BSPointerHandle<TESObjectREFR>& a_handle, BSTSmartPointer<QueuedHead>& a_head, std::uint32_t a_priority, QueuedFile* a_parent);  // compared: 0x195830
