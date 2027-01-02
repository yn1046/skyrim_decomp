// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers, CrashLogger PDB names, run-time type information and other sibling names through the merged units; the pinned image listing).
// Code origin: an instance of the merged hkArray; compared with momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkArray::~hkArray: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// hkArray, hkaSkeleton: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); from the included headers, labelled there
// Bone: GUESS(low); the elements are 16 bytes with a text first, and 0xbd85e0, 0xbd8810 and 0xbd88b0 beside this function destroy arrays with the element sizes of the other arrays of a skeleton
#pragma once

#include "bshavok/hkReferencedObject_af3a50.h"
#include "bshavok/hkaRagdollInstance_bf34e0.h"
