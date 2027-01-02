// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: the walk follows the cited sibling function; the handle look-up comes from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x216a40 BGSTextureUseMap::CollectTexUseDataRecursive
// Adapted bodies: CollectTexUseDataRecursive, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/bgstextureusemap.cpp:599
// node, leftOut, setRef, ref, handleValue, handle, isActor, childCount, geometry, property, visitor, i: GUESS(low)
#include "BGSTextureUseMap_216a40.h"

// Books the textures of the geometries at and below an object for the reference that the object belongs to. Hidden objects
// and the references on the list of the ones to leave out are skipped; so are actors, unless they are asked for.
void BGSTextureUseMap::CollectTexUseDataRecursive(NiAVObject* ap3D, bool abCheckActors)
{
    if (ap3D && !(ap3D->flags & NiAVObject::kHidden)) {
        NiNode* node = ap3D->AsNode();
        if (node) {
            bool leftOut = false;
            bool setRef = false;
            // a fade node is the root of what a reference shows
            if (node->AsFadeNode()) {
                NiPointer<TESObjectREFR> ref(node->userData);
                const std::uint32_t handleValue = ref ? ref->CreateRefHandle().value : g_invalidHandle219e55c.value;
                ObjectRefHandle handle;
                handle.value = handleValue;
                BSMapBase<ObjectRefHandle, bool>* leftOutRefs = g_leftOut21a3ec8;
                if (leftOutRefs) {
                    leftOutRefs->GetAt(handle, leftOut);
                }
                if (ref && !leftOut) {
                    bool isActor = false;
                    switch (ref->objectReference->formType) {
                    case FormType::NPC:
                    case kLeveledNPC:
                        isActor = true;
                    }
                    // NOTE: original tests the base object for null only after it has read its type
                    if ((isActor && !abCheckActors) || (ref->objectReference && ref->objectReference->IsLeftOut42())) {
                        return;
                    }
                    setRef = true;
                    g_currentRef21a3f50 = ref.get();
                }
            }
            if (!leftOut) {
                const std::uint32_t childCount = node->children._freeIdx;
                for (std::uint32_t i = 0; i < childCount; ++i) {
                    CollectTexUseDataRecursive(node->ChildAt(i), abCheckActors);
                }
            }
            if (setRef) {
                g_currentRef21a3f50 = nullptr;
            }
        } else {
            BSGeometry* geometry = ap3D->AsGeometry();
            if (geometry) {
                BSShaderProperty* property = ShaderPropertyOf(geometry);
                if (property) {
                    TextureUse visitor(this, g_currentRef21a3f50 ? g_currentRef21a3f50 : defaultUser);
                    property->ForEachTexture(visitor);
                }
            }
        }
    }
}
