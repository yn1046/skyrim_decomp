// Source exposure: mixed (pinned image listing; CrashLogger PDB names; community headers and the sibling parts of the included NiPointer.h).
// Code origin: original, from the pinned image listing; names from the CrashLogger PDB.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BGSDistantObjectBlock, BGSDistantObjectBlock::GetMesh: CRASHLOGGER_PDB(59818@2026.10.24)
// NiPointer, NiRefObject: from the included NiPointer.h, labelled there
// DistantObjectNode, DistantObjectNode::unk18, DistantObjectNode::unk7C, DistantObjectNode::children, DistantObjectNode::unk120, DistantObjectNode::childCount, DistantObjectChild, BGSDistantObjectBlock::unk00, BGSDistantObjectBlock::unk10, BGSDistantObjectBlock::rootNode, a_index: GUESS(low)
// DistantObjectNode::name, DistantObjectNode::scale: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); NiObjectNET::name as its text, and the scale of NiAVObject::local
// BGSDistantObjectBlock::attached, BGSDistantObjectBlock::Detach: GUESS(low); as in the merged unmapped/support/BGSTerrainNode_519350.h, on DistantBlock_519350 there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../gamebryo/nimain/NiPointer.h"

class DistantObjectNode;

// A child in the scene graph of a distant object block: another node or a piece of geometry.
class DistantObjectChild
{
public:
    virtual ~DistantObjectChild();
    virtual void Slot1();
    virtual void Slot2();
    virtual DistantObjectNode* AsNode();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* AsGeometry();
};

// The scene graph node that holds the meshes of a distant object block.
class DistantObjectNode : public NiRefObject
{
public:
    const char* name;                // 010
    std::uint8_t unk18[0x60];        // 018
    float scale;                     // 078, of the transform relative to the parent
    std::uint8_t unk7C[0x9C];        // 07C
    DistantObjectChild** children;   // 118
    std::uint32_t unk120;            // 120
    std::uint16_t childCount;        // 124
};

// A block of distant objects with its loaded model.
class BGSDistantObjectBlock
{
public:
    void* GetMesh(const std::uint32_t& a_index) const;
    void  Detach();  // callee at 0x5055f0; Owner5055f0::Release in its merged unit, which did not know the class

    std::uint64_t unk00;                  // 00
    NiPointer<DistantObjectNode> rootNode;  // 08
    std::uint8_t unk10;                   // 10
    bool attached;                        // 11
};
static_assert(offsetof(DistantObjectNode, scale) == 0x78, "scale offset");
static_assert(offsetof(DistantObjectNode, children) == 0x118, "children offset");
