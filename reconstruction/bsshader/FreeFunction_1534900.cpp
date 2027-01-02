// Source exposure: mixed (community declarations; CrashLogger PDB names; other repository units; the pinned image listing; a sibling resemblance reported by the origin check).
// Code origin: original reconstruction from the pinned image listing; the scene graph walk is adapted as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1534900 TraverseScenegraphGeometries<ApplyMaterialVisitor>
// Adapted bodies: TraverseScenegraphGeometries and IsLightingProperty from the merged gamebryo/nimain/NiAVObject_14ed030.h; the walk reads the child in place, as in the merged NiAVObject_21e870.h
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140680000_6_o2.cpp:723 resembles TraverseScenegraphGeometries (reported by the origin check after drafting; nothing was adapted from it; CC0-1.0)
#include "FreeFunction_1534900.h"

// Hands every geometry at or below an object to the visitor that lays a material object over it.
template BSVisitControl TraverseScenegraphGeometries<ApplyMaterialVisitor>(NiAVObject* a_object, ApplyMaterialVisitor& a_visitor);
