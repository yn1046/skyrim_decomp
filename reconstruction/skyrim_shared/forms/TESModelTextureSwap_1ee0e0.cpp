// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; the New Vegas Xbox 360 symbol file fnv-x360-pdb, through names in fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: the walk follows the cited sibling function; the steps for the shader property come from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1ee0e0 TESModelTextureSwap::SwapTexturesRecurse
// Adapted bodies: SwapTexturesRecurse, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/tesmodeltextureswap.cpp:85
// IsTextured, a_property, node, child, childCount, swap, property, textureSet, material, i: GUESS(low)
#include "TESModelTextureSwap_1ee0e0.h"

// Whether the textures of a property can be exchanged: it has to be exactly one for lighting or for grass.
inline bool IsTextured(const BSShaderProperty* a_property)
{
    return a_property && (a_property->GetRTTI() == &NiRTTI_BSLightingShaderProperty || a_property->GetRTTI() == &NiRTTI_BSGrassShaderProperty);
}

// Gives the geometries at and below an object the texture sets that the map has for them, and takes the used ones out of
// the map. The geometries are numbered in the order of the walk. Returns true once the map is empty, which ends the walk.
bool TESModelTextureSwap::SwapTexturesRecurse(NiAVObject* a_object, BSMapBase<int, TEX_SWAP*>* a_swapMap, std::uint32_t& a_geometryIndex)
{
    if (a_object) {
        NiNode* node = a_object->AsNode();
        if (node) {
            const std::uint32_t childCount = node->children._freeIdx;
            for (std::uint32_t i = 0; i < childCount; ++i) {
                NiAVObject* child = node->ChildAt(i);
                if (child && SwapTexturesRecurse(child, a_swapMap, a_geometryIndex)) {
                    return true;
                }
            }
        } else if (a_object->AsGeometry()) {
            TEX_SWAP* swap = nullptr;
            if (a_swapMap->GetAt(a_geometryIndex, swap) && swap) {
                if (swap->textureSet == BGSTextureSet::GetEmptyTextureSet()) {
                    // the empty set stands for a part that is not to be seen
                    a_object->SetAppCulled(true);
                } else {
                    BSLightingShaderProperty* property =
                        static_cast<BSLightingShaderProperty*>(ShaderPropertyOf(static_cast<BSGeometry*>(a_object)));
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
                        property->ValidateGeometryFlags(a_object->AsGeometry());
                        property->InitializeShader(a_object->AsGeometry());
                    }
                }
                a_swapMap->RemoveAt(a_geometryIndex);
                if (a_swapMap->GetCount() == 0) {
                    return true;
                }
            }
            ++a_geometryIndex;
        }
    }
    return false;
}
