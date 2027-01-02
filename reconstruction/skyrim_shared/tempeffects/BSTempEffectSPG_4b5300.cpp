// Source exposure: mixed (Fallout 4 sibling decompilation, through the merged header named below; community declarations; CrashLogger PDB names; the pinned image listing, RTTI).
// Code origin: the classes and the steps of the body follow the merged skyrim_shared/tempeffects/BSTempEffectSPG_4b4d70.h; offsets and callees come from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x4b5300 BSTempEffectSPG::KeepVisible
// Adapted bodies: BSTempEffectSPG::KeepVisible from that merged header, which follows momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140730000_7_o2_mbstarrayheap.cpp (CC0-1.0)
// kSkyChild, ChildOf, a_node, a_index, cell, cellNode, skyNode, updateData: GUESS(low)
#include "BSTempEffectSPG_4b5300.h"

namespace
{
// guess: the place of the sky part among the children of the node of a cell
constexpr std::uint16_t kSkyChild = 4;

// The child of a_node at a place, or null without a node or past the last place.
inline NiAVObject* ChildOf(const NiNode* a_node, std::uint16_t a_index)
{
    if (a_node && a_index < a_node->children._size) {
        return a_node->children.GetAt(a_index).get();
    }
    return nullptr;
}
}

// Keeps the particles under the fifth child of the node of the cell of the player, moves them to the camera and updates them.
// NOTE: original does not test whether that child exists before it attaches the particles to it.
void BSTempEffectSPG::KeepVisible()
{
    TESObjectCELL* const cell = g_player3230778->parentCell;
    const NiNode* const  cellNode = cell->GetCell3D();
    NiNode* const        skyNode = static_cast<NiNode*>(ChildOf(cellNode, kSkyChild));
    if (skyNode != spg3D->parent) {
        skyNode->AttachChild(spg3D.get(), true);
    }
    spg3D->localTranslate = g_worldSceneGraph3230740->camera->localTranslate;
    NiUpdateData updateData = { 0.0F, 0 };
    spg3D->UpdateObjectUpwards(updateData);
}
