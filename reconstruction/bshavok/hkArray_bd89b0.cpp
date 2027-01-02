// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers, CrashLogger PDB names, run-time type information and other sibling names through the merged units; the pinned image listing).
// Code origin: an instance of the merged hkArray; compared with momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141630000_7_o2.cpp:879
// 0xbd89b0 hkArray<hkaSkeleton::Bone>::~hkArray
// CI hash: 0xbd89b0 ??1?$hkArray@UBone@hkaSkeleton@@@@QEAA@XZ
// Adapted bodies: none here; the destructor is that of the merged hkArray
#include "hkArray_bd89b0.h"

// Destroys the bones of a skeleton, the last one first, and gives the storage the array owns back to Havok's container heap.
template hkArray<hkaSkeleton::Bone>::~hkArray();  // compared: 0xbd89b0
