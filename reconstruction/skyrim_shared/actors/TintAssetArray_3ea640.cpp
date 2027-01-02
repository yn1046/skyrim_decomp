// Source exposure: mixed (the pinned image listing; community declarations; through the included headers: CrashLogger PDB names, run-time type information, sibling-build symbol names, sibling decompilation code).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x3ea640 TintAssetArray::DeleteAssets
// Adapted bodies: the walk that deletes the elements follows DeleteElements in the merged skyrim_shared/actors/TESNPC_3bbf50.h
#include "TintAssetArray_3ea640.h"

// The tints go first, each with its lists and its file name, then the storage of the array itself.
void TintAssetArray::DeleteAssets(bool a_freeStorage)
{
    auto deleteAsset = [](TintAsset*& a_asset) {
        delete a_asset;
        return BSContainer::ForEachResult::kContinue;
    };
    ForEach(deleteAsset);
    Clear(a_freeStorage);
}
