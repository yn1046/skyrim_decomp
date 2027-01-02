// Source exposure: mixed (the pinned image listing; community declarations; through the included headers: CrashLogger PDB names, run-time type information, sibling-build symbol names, sibling decompilation code).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: the walk that deletes the elements follows DeleteElements in the merged skyrim_shared/actors/TESNPC_3bbf50.h
// TintAsset, TintLayer: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); nested in TESRace::FaceRelatedData there. Declared again because the merged skyrim/interface/RaceSexMenu_96d6d0.h and skyrim_shared/actors/TESNPC_3c1570.h show the file name of a layer as bytes, and TESNPC_3be3c0.h and TESNPC_3c8870.h leave out its lists, so that the destructor would lack a step. The lists are members of the tint itself here and stand in a struct Presets there; the exception data of this function has no step for such a struct
// index, skinTone, file, presetDefault, colors, defaultValues, indices, texture, BGSColorForm: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TintAssetArray: GUESS(low) STANDIN; the class is known only as the array type of FaceRelatedData::tintMasks
// TintAssetArray::DeleteAssets, a_freeStorage, a_asset, deleteAsset, unk03, unk04: GUESS(low)
// BSTArray, BSContainer, ForEachResult, kContinue, ForEach, Clear: from bscore/BSTArray_3ac6e0.h, labelled there
// TESTexture: from skyrim_shared/forms/TESTexture_1f2a60.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSTArray_3ac6e0.h"
#include "skyrim_shared/forms/TESTexture_1f2a60.h"

class BGSColorForm;

// One tint that a race offers for a face.
struct TintAsset
{
    // The picture of the tint and the part of the face it is for.
    struct TintLayer
    {
        std::uint16_t index;          // 00
        std::uint8_t  skinTone;       // 02
        std::uint8_t  unk03;          // 03
        std::uint32_t unk04;          // 04
        TESTexture    file;           // 08
        BGSColorForm* presetDefault;  // 18
    };
    static_assert(offsetof(TintLayer, file) == 0x08, "TintLayer::file offset");
    static_assert(sizeof(TintLayer) == 0x20, "TintLayer size");

    TintLayer               texture;        // 00
    BSTArray<BGSColorForm*> colors;         // 20, the colours to choose from
    BSTArray<float>         defaultValues;  // 38, their strengths
    BSTArray<std::uint16_t> indices;        // 50, their numbers
};
static_assert(offsetof(TintAsset, colors) == 0x20, "TintAsset::colors offset");
static_assert(offsetof(TintAsset, defaultValues) == 0x38, "TintAsset::defaultValues offset");
static_assert(offsetof(TintAsset, indices) == 0x50, "TintAsset::indices offset");
static_assert(sizeof(TintAsset) == 0x68, "TintAsset size");

// An array that owns the tints it points to.
class TintAssetArray : public BSTArray<TintAsset*>
{
public:
    // Deletes every tint and empties the array; its own storage is freed when a_freeStorage is set.
    void DeleteAssets(bool a_freeStorage);  // compared: 0x3ea640
};
static_assert(sizeof(TintAssetArray) == 0x18, "TintAssetArray size");
