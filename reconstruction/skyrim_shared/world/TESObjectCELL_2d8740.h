// Source exposure: mixed (the pinned image listing; community headers; the sources of the included headers).
// Code origin: original declarations; offsets from the pinned image listing
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Actor, ShadowSceneNode, REFR_LIGHT, NiLight: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views, only what the unit uses; REFR_LIGHT::light from there too
// ShadowSceneNode::AddLight, ShadowSceneNode::AttachObjectToList: from the merged bsshader/ShadowSceneNode units, labelled there
// BSPortalGraph, ShadowSceneNode::portalGraph: CRASHLOGGER_PDB(59818@2026.10.24); partial views
// StageAlwaysRenderChildRemove, a_child: from the merged gamebryo/nimain/BSPortalGraph_fda4e0.h, labelled there
// Actor::Function6d7510, GetScenePortalGraph, GetStaticNode, kStaticNode, unk128, a_light, a_isShadowLight, a_secondary, a_scene, a_object, a_cell3D: GUESS(low)
// g_shadowSceneNode: GUESS(low); the name of several merged units
#pragma once

#include <cstddef>
#include <cstdint>

#include "NiNode_2b9750.h"
#include "TESObjectCELL_2d94b0.h"

class NiLight;

// The light that a reference casts.
struct REFR_LIGHT
{
    NiLight* light;  // 00
};

// The rooms and portals of a cell.
class BSPortalGraph
{
public:
    void StageAlwaysRenderChildRemove(NiAVObject* a_child);  // callee at 0xfda4e0
};

// The root of the lit scene.
class ShadowSceneNode : public NiNode
{
public:
    void AddLight(NiLight* a_light, bool a_isShadowLight);            // callee at 0x150c7b0
    void AttachObjectToList(NiAVObject* a_object, bool a_secondary);  // callee at 0x150e780

    std::uint64_t  unk128[32];   // 128
    BSPortalGraph* portalGraph;  // 228
};
static_assert(offsetof(ShadowSceneNode, portalGraph) == 0x228, "ShadowSceneNode::portalGraph offset");

extern ShadowSceneNode* g_shadowSceneNode;  // data at 0x20d68b0

// The rooms and portals that the scene is drawn with.
inline BSPortalGraph* GetScenePortalGraph() { return g_shadowSceneNode->portalGraph; }

class Actor : public TESObjectREFR
{
public:
    void Function6d7510(ShadowSceneNode* a_scene);  // callee at 0x6d7510
};

// The child of a cell's node below which the 3D that does not move hangs.
constexpr std::uint16_t kStaticNode = 4;

inline NiAVObject* GetStaticNode(const NiNode* a_cell3D)
{
    return a_cell3D && kStaticNode < a_cell3D->children._size ? a_cell3D->children.GetAt(kStaticNode).get() : nullptr;
}
