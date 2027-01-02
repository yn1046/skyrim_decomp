// Source exposure: mixed (the pinned image listing; community headers and CrashLogger PDB names through the included header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ReleasePortalGraph: GUESS(low); the name the merged bsshader/ShadowSceneNode_R5D.h gives this callee, a free function here because the included BSLight does not declare it
// RemoveLights, RemoveInOrder, kNoIndex, a_light, a_array, a_data, a_size, a_index, a_count, lights, index, i, room, portal, node: GUESS(low)
// BSLight, BSMultiBoundRoom, BSPortal, BSPortalSharedNode, BSPortalGraph, BSTArray, BSTArrayBase, FindArrayIndex: from ShadowSceneNode_1512540.h, labelled there
#pragma once

#include <cstdint>

#include "ShadowSceneNode_1512540.h"

// Stands for no place in an array.
constexpr std::uint32_t kNoIndex = 0xFFFFFFFF;

// Takes lights out of an array and keeps the order of the others.
void RemoveLights(BSTArray<BSLight*>& a_array, std::uint32_t a_index, std::uint32_t a_count);  // callee at 0x1569b30

// Takes pointers out of an array and moves the following ones down, which keeps the order.
inline void RemoveInOrder(BSTArrayBase& a_array, void* a_data, std::uint32_t a_size, std::uint32_t a_index, std::uint32_t a_count)
{
    if (a_count == a_size) {
        if (a_data) {
            a_array.iSize = 0;
        }
    } else {
        a_array.MoveItems(a_data, a_index, a_index + a_count, a_size - a_index - a_count, sizeof(void*));
        a_array.iSize -= a_count;
    }
}

void ReleasePortalGraph(BSLight* a_light);  // compared: 0x15772e0
