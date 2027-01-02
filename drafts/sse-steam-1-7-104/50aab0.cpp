// Near miss: 98.15% | register-schedule
// Source exposure: mixed (the pinned image listing; community headers, CrashLogger PDB names and names of the 2013 linker map through the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the headers
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x50aab0 Function50aab0
// Adapted bodies: none
#include "include/50aab0/Function50aab0.h"

// guess: asks for the tree file of one square of the distant landscape. The old trees are given up when the file cannot be had.
BSResource::ErrorCode Function50aab0(Handle50d940& a_trees, BGSTerrainNode* a_node, std::uint32_t a_level, std::int16_t a_x, std::int16_t a_y)
{
    // The database wants the path without the leading "Data\".
    constexpr std::size_t kDataFolderLength = 5;

    char path[260];
    Function51cb50(path, sizeof(path), a_node->manager->worldSpace->GetFormEditorID(), a_x, a_y, a_level);

    const TreeRequestArgs args = { a_node, a_level };
    const BSResource::ErrorCode result = g_subsystemC31f4e38->table.FindAndRequest(path + kDataFolderLength, a_trees, 0, args);
    if (result != BSResource::ErrorCode::kNone && result != BSResource::ErrorCode::kBusy) {
        Function50d940(&a_trees, nullptr);
    }
    return result;
}
