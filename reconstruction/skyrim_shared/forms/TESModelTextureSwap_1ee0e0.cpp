// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: the walk follows the cited sibling function; the steps for the shader property come from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1ee0e0 TESModelTextureSwap::SwapTexturesRecurse
// Adapted bodies: SwapTexturesRecurse, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/tesmodeltextureswap.cpp:85
// IsTextured, a_property, node, child, childCount, swap, geomIndex, property, textureSet, material, i: GUESS(low)
#include "TESModelTextureSwap_1ee0e0.h"

// Whether the textures of a property can be exchanged: it has to be exactly one for lighting or for grass.
inline bool IsTextured(const BSShaderProperty* a_property)
{
    return a_property && (a_property->GetRTTI() == &NiRTTI_BSLightingShaderProperty || a_property->GetRTTI() == &NiRTTI_BSGrassShaderProperty);
}

// Gives the geometries at and below an object the texture sets that the map has for them, and takes the used ones out of
// the map. The geometries are numbered in the order of the walk. Returns true once the map is empty, which ends the walk.
bool TESModelTextureSwap::SwapTexturesRecurse(NiAVObject* ap3D, BSMapBase<int, TEX_SWAP*>* apSwapMap, int& aiGeomIndex)
{
    if (ap3D) {
        NiNode* node = ap3D->AsNode();
        if (node) {
            const std::uint32_t childCount = node->children._freeIdx;
            for (std::uint32_t i = 0; i < childCount; ++i) {
                NiAVObject* child = node->ChildAt(i);
                if (child && SwapTexturesRecurse(child, apSwapMap, aiGeomIndex)) {
                    return true;
                }
            }
        } else if (ap3D->AsGeometry()) {
            TEX_SWAP* swap = nullptr;
            // the lookup takes its key by reference; it gets a copy, not the counter that all levels of the walk share
            const int geomIndex = aiGeomIndex;
            if (apSwapMap->GetAt(geomIndex, swap) && swap) {
                if (swap->textureSet == BGSTextureSet::GetEmptyTextureSet()) {
                    // the empty set stands for a part that is not to be seen
                    ap3D->SetAppCulled(true);
                } else {
                    BSLightingShaderProperty* property =
                        static_cast<BSLightingShaderProperty*>(ShaderPropertyOf(static_cast<BSGeometry*>(ap3D)));
                    if (IsTextured(property)) {
                        BSTextureSet* textureSet = swap->textureSet->ToShaderTextureSet();
                        // A material with a zero here is probably shared, so the property gets a copy of its own first.
                        if (property->material->unk30 == 0) {
                            property->LinkMaterial(property->material, true);
                        }
                        BSLightingShaderMaterialBase* material = static_cast<BSLightingShaderMaterialBase*>(property->material);
                        material->textureSet = textureSet;
                        material->ClearTextures();
                        property->OnLoadTextureSet(0);
                        property->ValidateGeometryFlags(ap3D->AsGeometry());
                        property->InitializeShader(ap3D->AsGeometry());
                    }
                }
                apSwapMap->RemoveAt(aiGeomIndex);
                if (apSwapMap->GetCount() == 0) {
                    return true;
                }
            }
            ++aiGeomIndex;
        }
    }
    return false;
}
