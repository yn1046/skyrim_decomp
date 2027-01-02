// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; the New Vegas Xbox 360 symbol file fnv-x360-pdb, through names in fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: declarations follow the cited sibling file and the community headers; offsets come from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/bgstextureusemap.cpp:599
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/modelloader.cpp:2113
// BGSTextureUseMap, CollectTexUseDataRecursive: SYMBOLS(fnv-x360-pdb); read through the cited sibling file
// ap3D, abCheckActors: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// BGSTextureUseMap::TextureUse: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectREFR, TESBoundObject, objectReference, ObjectRefHandle: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views
// The merged view of TESObjectREFR cannot be included here: it brings its own NiPoint3 and NiMatrix3.
// kLeveledNPC: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); FormType::LeveledNPC there
// TESObjectREFR::IsMarker: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0); the second cited sibling file has the member with the same test and gives the symbol file as the source of its name
// CreateRefHandle, GetBaseObject, TESBoundObject::IsMarker: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Slot3B, Slot3C, Slot3D, Slot3E, Slot3F, Slot40, Slot41, HandleValueOf, a_ref, g_invalidHandle219e55c, g_leftOut21a3ec8, g_currentRef21a3f50, defaultUser, useMap, user, a_useMap, a_user, unk30: GUESS(low)
// BSHandleRefObject, BSMapBase, BSPointerHandle, BSUntypedPointerHandle, BSShaderProperty, NiAVObject, NiNode, NiPointer, NiSourceTexture, TESForm: from the included headers, labelled there
#pragma once

#include "bscore/BSScrapMap_1edcb0.h"
#include "gamebryo/nimain/NiAVObject_14ed030.h"
#include "skyrim_shared/forms/TESForm.h"
#include "skyrim_shared/refs/BSHandleRefObject.h"

using ObjectRefHandle = BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<20, 6>>;

// The type of a list that an actor is drawn from; the included form header does not name it yet.
constexpr FormType kLeveledNPC = static_cast<FormType>(0x2C);

// The kind of thing that a reference places.
class TESBoundObject : public TESForm
{
public:
    virtual void Slot3B();  // 3B
    virtual void Slot3C();  // 3C
    virtual void Slot3D();  // 3D
    virtual void Slot3E();  // 3E
    virtual void Slot3F();  // 3F
    virtual void Slot40();  // 40
    virtual void Slot41();  // 41
    virtual bool IsMarker();  // 42
};

// A thing placed in the world.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle CreateRefHandle();  // callee at 0x2f60c0

    // The base form the reference was placed from.
    TESBoundObject* GetBaseObject() const { return objectReference; }

    // Tells whether the base object is a marker of the editor. A reference can be without a base object; it counts as no marker.
    bool IsMarker() const { return objectReference && objectReference->IsMarker(); }

    std::uint8_t    unk30[0x10];      // 30
    TESBoundObject* objectReference;  // 40
};
static_assert(offsetof(TESObjectREFR, objectReference) == 0x40, "TESObjectREFR::objectReference offset");

extern const ObjectRefHandle g_invalidHandle219e55c;  // data at 0x219e55c; the handle that names nothing

// The value of a reference's handle, or that of the empty handle without a reference. It is the number and not the handle
// because the original fills in the caller's handle directly, without a second one in between.
inline std::uint32_t HandleValueOf(TESObjectREFR* a_ref)
{
    return a_ref ? a_ref->CreateRefHandle().value : g_invalidHandle219e55c.value;
}

// The references that CollectTexUseDataRecursive leaves out.
extern BSMapBase<ObjectRefHandle, bool>* g_leftOut21a3ec8;  // data at 0x21a3ec8

// The reference whose objects are looked at.
extern TESObjectREFR* g_currentRef21a3f50;  // data at 0x21a3f50

// The textures in use, each with what uses it. Partial view.
class BGSTextureUseMap
{
public:
    // Is shown each texture of a property on behalf of one user.
    class TextureUse : public BSShaderProperty::ForEachVisitor
    {
    public:
        TextureUse(BGSTextureUseMap* a_useMap, TESObjectREFR* a_user) : useMap(a_useMap), user(a_user) {}
        std::uint32_t Accept(NiSourceTexture* a_texture) override;  // 01, at 0x217820

        BGSTextureUseMap* useMap;  // 08
        TESObjectREFR*    user;    // 10
    };

    void CollectTexUseDataRecursive(NiAVObject* ap3D, bool abCheckActors);  // compared: 0x216a40

    TESObjectREFR* defaultUser;  // 00; stands for the objects that belong to no reference
};
