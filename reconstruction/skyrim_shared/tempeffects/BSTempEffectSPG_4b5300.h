// Source exposure: mixed (Fallout 4 sibling decompilation, through the merged header named below; community declarations; CrashLogger PDB names; the pinned image listing, RTTI).
// Code origin: the classes and the steps of the body follow the merged skyrim_shared/tempeffects/BSTempEffectSPG_4b4d70.h; offsets and callees come from the pinned image listing.
// Adapted bodies: BSTempEffectSPG::KeepVisible from that merged header, which follows momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140730000_7_o2_mbstarrayheap.cpp (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140730000_7_o2_mbstarrayheap.cpp:80 (through that merged header)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTempEffectSPG: EXE_RTTI; declared again because BSTempEffectSPG_4b4d70.h, the only merged header with KeepVisible, defines it inside the class, where no code of its own is emitted
// NiAVObject, NiNode, NiCamera, BSSceneGraph, SceneGraph, TESObjectCELL: EXE_RTTI STANDIN; partial views
// BSTempEffectSPG::KeepVisible: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// BSTempEffectSPG::Update, BSTempEffectSPG::data, BSTempEffectSPG::spg3D, BGSShaderParticleGeometryData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiAVObject::parent, NiNode::AttachChild, NiNode::children, BSSceneGraph::camera, a_child, a_firstAvail: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiUpdateData, NiUpdateData::time, NiUpdateData::flags, a_data: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectCELL::GetCell3D, NiAVObject::UpdateObjectUpwards: CRASHLOGGER_PDB(59818@2026.10.24); the second without its old-build address suffix
// a_delta, BSTempEffectSPG::totalFadeTime, BSTempEffectSPG::fadeTime, BSTempEffectSPG::fadeIn: GUESS(low); as in the merged BSTempEffectSPG_4b4d70.h
// NiAVObject::Slot25 to NiAVObject::Slot34, NiAVObject::unk10, NiAVObject::unk38, NiAVObject::localTranslate, NiAVObject::unk78: GUESS(low)
// g_worldSceneGraph3230740: GUESS(low); the name and type used most often in merged units, for example skyrim_shared/world/BGSTerrainManager_516f50.h
// BSTempEffect, NiObject: from skyrim_shared/tempeffects/BSTempEffect.h, labelled there
// PlayerCharacter, g_player3230778: from skyrim_shared/actors/PlayerCharacter_741580.h, labelled there
// NiPoint3: from gamebryo/nimain/NiPoint3_f23b90.h (through PlayerCharacter_741580.h), labelled there
// NiPointer, NiTObjectArray: from skyrim_shared/refs/BSPointerHandleLookup.h (through PlayerCharacter_741580.h) and gamebryo/nimain/NiTArray_150ed00.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "gamebryo/nimain/NiTArray_150ed00.h"
#include "skyrim_shared/actors/PlayerCharacter_741580.h"
#include "skyrim_shared/tempeffects/BSTempEffect.h"

class BGSShaderParticleGeometryData;
class NiNode;

struct NiUpdateData
{
    float         time;   // 00
    std::uint32_t flags;  // 04
};

// Partial view: only the parent and the place below it.
class NiAVObject : public NiObject
{
public:
    virtual void Slot25();  // 25
    virtual void Slot26();  // 26
    virtual void Slot27();  // 27
    virtual void Slot28();  // 28
    virtual void Slot29();  // 29
    virtual void Slot2A();  // 2A
    virtual void Slot2B();  // 2B
    virtual void Slot2C();  // 2C
    virtual void Slot2D();  // 2D
    virtual void Slot2E();  // 2E
    virtual void Slot2F();  // 2F
    virtual void Slot30();  // 30
    virtual void Slot31();  // 31
    virtual void Slot32();  // 32
    virtual void Slot33();  // 33
    virtual void Slot34();  // 34

    void UpdateObjectUpwards(NiUpdateData& a_data);  // callee at 0xee0930

    std::uint8_t unk10[0x20];     // 10
    NiNode*      parent;          // 30
    std::uint8_t unk38[0x34];     // 38
    NiPoint3     localTranslate;  // 6C
    std::uint8_t unk78[0x98];     // 78
};
static_assert(offsetof(NiAVObject, parent) == 0x30, "NiAVObject::parent offset");
static_assert(offsetof(NiAVObject, localTranslate) == 0x6C, "NiAVObject::localTranslate offset");
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");

class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* a_child, bool a_firstAvail);  // 35

    NiTObjectArray<NiPointer<NiAVObject>> children;  // 110
};
static_assert(offsetof(NiNode, children) == 0x110, "NiNode::children offset");
static_assert(sizeof(NiNode) == 0x128, "NiNode size");

class NiCamera : public NiAVObject
{
};

class BSSceneGraph : public NiNode
{
public:
    NiPointer<NiCamera> camera;  // 128
};
static_assert(offsetof(BSSceneGraph, camera) == 0x128, "BSSceneGraph::camera offset");

class SceneGraph : public BSSceneGraph
{
};

class TESObjectCELL
{
public:
    NiNode* GetCell3D() const;  // callee at 0x2be360
};

extern NiPointer<SceneGraph> g_worldSceneGraph3230740;  // data at 0x3230740

// The effect that shows the falling particles of a weather.
class BSTempEffectSPG : public BSTempEffect
{
public:
    ~BSTempEffectSPG() override;  // 00

    bool Update(float a_delta) override;  // 28

    void KeepVisible();  // compared: 0x4b5300

    BGSShaderParticleGeometryData* data;           // 30
    NiPointer<NiAVObject>          spg3D;          // 38
    float                          totalFadeTime;  // 40
    float                          fadeTime;       // 44
    bool                           fadeIn;         // 48
};
static_assert(offsetof(BSTempEffectSPG, spg3D) == 0x38, "BSTempEffectSPG::spg3D offset");
static_assert(offsetof(BSTempEffectSPG, fadeIn) == 0x48, "BSTempEffectSPG::fadeIn offset");
static_assert(sizeof(BSTempEffectSPG) == 0x50, "BSTempEffectSPG size");
