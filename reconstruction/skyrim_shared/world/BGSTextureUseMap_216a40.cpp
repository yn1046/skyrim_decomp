// Source exposure: mixed (the public New Vegas decompilation fnv_decomp; the New Vegas Xbox 360 symbol file fnv-x360-pdb, through names in fnv_decomp; CrashLogger PDB names; community headers; merged headers of this repository; type names in the image; the pinned image listing).
// Code origin: the walk follows the cited sibling function; the handle look-up comes from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x216a40 BGSTextureUseMap::CollectTexUseDataRecursive
// Adapted bodies: CollectTexUseDataRecursive, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/fallout_shared/bgstextureusemap.cpp:599
// node, leftOut, leftOutRefs, changedRef, ref, handle, actorBase, childCount, geometry, property, visitor, i: GUESS(low)
#include "BGSTextureUseMap_216a40.h"

// Shows the textures of the geometries at and below an object to a TextureUse visitor, together with the reference that
// the object belongs to. Hidden objects, markers and the references on the list of the ones to leave out are skipped; so are
// actors, unless they are asked for.
void BGSTextureUseMap::CollectTexUseDataRecursive(NiAVObject* a_object, bool a_checkActors)
{
    if (a_object && !(a_object->flags & NiAVObject::kHidden)) {
        NiNode* node = a_object->AsNode();
        if (node) {
            bool leftOut = false;
            bool changedRef = false;
            // a fade node is the root of what a reference shows
            if (node->AsFadeNode()) {
                NiPointer<TESObjectREFR> ref(node->userData);
                ObjectRefHandle handle;
                handle.value = HandleValueOf(ref.get());
                BSMapBase<ObjectRefHandle, bool>* leftOutRefs = g_leftOut21a3ec8;
                if (leftOutRefs) {
                    leftOutRefs->GetAt(handle, leftOut);
                }
                if (ref && !leftOut) {
                    bool actorBase = false;
                    // NOTE: original reads the base object without a test here; the test in IsMarker comes later
                    switch (ref->GetBaseObject()->formType) {
                    case FormType::NPC:
                    case kLeveledNPC:
                        actorBase = true;
                    }
                    if ((actorBase && !a_checkActors) || ref->IsMarker()) {
                        return;
                    }
                    changedRef = true;
                    g_currentRef21a3f50 = ref.get();
                }
            }
            if (!leftOut) {
                const std::uint32_t childCount = node->children._freeIdx;
                for (std::uint32_t i = 0; i < childCount; ++i) {
                    CollectTexUseDataRecursive(node->ChildAt(i), a_checkActors);
                }
            }
            if (changedRef) {
                g_currentRef21a3f50 = nullptr;
            }
        } else {
            BSGeometry* geometry = a_object->AsGeometry();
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
