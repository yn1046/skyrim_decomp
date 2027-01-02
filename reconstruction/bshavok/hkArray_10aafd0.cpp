// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing; through the included headers, community headers and CrashLogger PDB names).
// Code origin: an instance of the merged hkArray; compared with momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141f50000_6_o2.cpp:180
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x10aafd0 hkArray<hkGeometry>::~hkArray
// CI hash: 0x10aafd0 ??1?$hkArray@UhkGeometry@@@@QEAA@XZ
// Adapted bodies: none; the body is hkArray::~hkArray in the merged bshavok/hkReferencedObject_af3a50.h
#include "hkArray_10aafd0.h"

// Destroys a list of triangle meshes: every mesh, the last one first, then the list's storage if the list owns it.
template hkArray<hkGeometry>::~hkArray();  // compared: 0x10aafd0
