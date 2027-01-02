// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; community headers, CrashLogger PDB names and layouts through NiAVObject.h; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// GetObjectCountInSceneGraph, count, node: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// i: GUESS(low)
// NiAVObject, NiNode: from gamebryo/nimain/NiAVObject.h, labelled there
// ChildAt, IsDecalName, IsBlockName, a_object, a_ignoreDecals, a_onlyBlocks: from gamebryo/nimain/FreeFunction_226130.h, labelled there
#pragma once

#include "FreeFunction_226130.h"

std::int32_t GetObjectCountInSceneGraph(NiAVObject* a_object, bool a_ignoreDecals, bool a_onlyBlocks);  // compared: 0x223ff0
