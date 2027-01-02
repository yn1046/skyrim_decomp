// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; community headers, CrashLogger PDB names and layouts through NiAVObject.h; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// 0x223ff0 GetObjectCountInSceneGraph
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1401c0000_e_o2.cpp:1214
// Adapted bodies: GetObjectCountInSceneGraph
#include "FreeFunction_223ff0.h"

// Counts the triangle shapes at and below an object.
// Ignoring decals also leaves out shapes without a name; counting only blocks without ignoring decals needs every shape to have one.
std::int32_t GetObjectCountInSceneGraph(NiAVObject* a_object, bool a_ignoreDecals, bool a_onlyBlocks)
{
    std::int32_t count = 0;
    if (a_object) {
        if (a_object->AsTriShape()) {
            if ((!a_ignoreDecals || (a_object->name.value && !IsDecalName(a_object->name.value))) &&
                (!a_onlyBlocks || IsBlockName(a_object->name.value))) {
                count = 1;
            }
        } else if (NiNode* node = a_object->AsNode()) {
            for (std::uint32_t i = 0; i < node->childrenSize; ++i) {
                count += GetObjectCountInSceneGraph(ChildAt(*node, i), a_ignoreDecals, a_onlyBlocks);
            }
        }
    }
    return count;
}
