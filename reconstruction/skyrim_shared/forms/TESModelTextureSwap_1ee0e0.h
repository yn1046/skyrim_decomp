// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; the New Vegas Xbox 360 symbol file fnv-x360-pdb, through names in fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: the walk follows the cited sibling function; declarations follow the community headers and the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/tesmodeltextureswap.cpp:85
// TESModelTextureSwap, SwapTexturesRecurse: SYMBOLS(fnv-x360-pdb); read through the cited sibling file
// ap3D, apSwapMap, aiGeomIndex: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// BGSTextureSet, ToShaderTextureSet: CRASHLOGGER_PDB(59818@2026.10.24)
// TEX_SWAP: EXE_RTTI; partial view
// TEX_SWAP::textureSet, TEX_SWAP::index3D: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); members of AlternateTexture there
// BSShaderMaterial, BSLightingShaderMaterialBase, BSLightingShaderMaterialBase::textureSet, BSTextureSet, unk30, unk34, GetFeature, GetType, OnLoadTextureSet, ClearTextures, NiRTTI_BSGrassShaderProperty: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views, the later virtual functions are not declared
// Create, CopyMembers, DoIsCopy, ComputeCRC32, GetDefault, a_other, a_arg1, a_textureSet: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GetEmptyTextureSet: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// unk08, unk38: GUESS(low)
// BSMapBase, NiRTTI_BSLightingShaderProperty, NiAVObject, NiNode, NiObject, NiPointer, BSGeometry, BSShaderProperty, BSLightingShaderProperty: from the included headers, labelled there
// The views of the shader materials are partial: the merged headers that declare them bring their own NiRefObject, NiPointer and NiColor.
#pragma once

#include "bscore/BSScrapMap_1edcb0.h"
#include "gamebryo/nimain/NiAVObject_14ed030.h"

// The type record of the property that grass is drawn with.
extern const NiRTTI NiRTTI_BSGrassShaderProperty;

// The textures of one surface.
class BSTextureSet : public NiObject
{
};

// A texture set of the game data.
class BGSTextureSet
{
public:
    static BGSTextureSet* GetEmptyTextureSet();  // callee at 0x32dd70

    BSTextureSet* ToShaderTextureSet();  // callee at 0x32d720
};

// One texture set that a model is to have in place of its own, and the geometry it is for.
struct TEX_SWAP
{
    BGSTextureSet* textureSet;  // 00
    std::uint32_t  index3D;     // 08
};

// What a shader property draws with.
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();                          // 00
    virtual BSShaderMaterial* Create();                   // 01
    virtual void CopyMembers(BSShaderMaterial* a_other);  // 02
    virtual bool DoIsCopy(BSShaderMaterial* a_other);     // 03
    virtual std::uint32_t ComputeCRC32();                 // 04
    virtual BSShaderMaterial* GetDefault();               // 05
    virtual std::int32_t GetFeature() const;              // 06
    virtual std::int32_t GetType() const;                 // 07

    std::uint8_t  unk08[0x28];  // 08
    std::uint32_t unk30;        // 30
    std::uint32_t unk34;        // 34
};
static_assert(sizeof(BSShaderMaterial) == 0x38, "BSShaderMaterial size");

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    virtual void OnLoadTextureSet(std::uint64_t a_arg1, BSTextureSet* a_textureSet);  // 08
    virtual void ClearTextures();                                                     // 09

    std::uint8_t            unk38[0x40];  // 38
    NiPointer<BSTextureSet> textureSet;   // 78
};
static_assert(offsetof(BSLightingShaderMaterialBase, textureSet) == 0x78, "BSLightingShaderMaterialBase::textureSet offset");

class TESModelTextureSwap
{
public:
    // guess: the counter is unsigned, although the sibling has a signed one. The key of the map is signed, and the original looks
    // up a converted copy of the counter; a counter of the key's own type would be passed on as it is.
    static bool SwapTexturesRecurse(NiAVObject* ap3D, BSMapBase<int, TEX_SWAP*>* apSwapMap, std::uint32_t& aiGeomIndex);  // compared: 0x1ee0e0
};
