// Source exposure: mixed (sibling decompilation code; community headers, CrashLogger PDB names and layouts through NiAVObject.h; the pinned image listing).
// Code origin: original declarations from the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// RecurseAndGetObjectIndexInSceneGraph: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// g_decalNamePrefix1803850, g_blockNamePrefix1803858, a_object, a_target, a_index, a_ignoreDecals, a_onlyBlocks, ChildAt, a_node: GUESS(low)
// IsDecalName, IsBlockName, a_name, kDecalPrefixLength, kBlockPrefixLength: GUESS(low)
#pragma once

#include <cstring>

#include "NiAVObject.h"

// The starts of the names that mark decals and blocks.
extern const char g_decalNamePrefix1803850[];
extern const char g_blockNamePrefix1803858[];

bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject* a_object, NiAVObject* a_target, std::int32_t& a_index, bool a_ignoreDecals, bool a_onlyBlocks);

// The child in one place of a node's list, which may be empty.
inline NiAVObject* ChildAt(const NiNode& a_node, std::uint32_t a_index)
{
    return a_node.children[a_index];
}

// Whether an object name, which must not be null, starts like that of a decal.
inline bool IsDecalName(const char* a_name)
{
    constexpr std::size_t kDecalPrefixLength = 5;
    return std::strncmp(a_name, g_decalNamePrefix1803850, kDecalPrefixLength) == 0;
}

// Whether an object name, which must not be null, starts like that of a block.
inline bool IsBlockName(const char* a_name)
{
    constexpr std::size_t kBlockPrefixLength = 7;
    return std::strncmp(a_name, g_blockNamePrefix1803858, kBlockPrefixLength) == 0;
}
