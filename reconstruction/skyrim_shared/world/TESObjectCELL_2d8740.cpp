// Source exposure: mixed (the pinned image listing; community headers; a Fallout 4 sibling source; the sources of the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the headers
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x2d8740 TESObjectCELL::PerformCellNodeAttach
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1403e0000_3_f4.cpp:908 has steps similar to PerformCellNodeAttach (nothing was adapted from it; CC0-1.0)
// Adapted bodies: none
#include "TESObjectCELL_2d8740.h"

// Puts the 3D of a reference below a node of the cell, or below the nodes of its multibounds, and hands it to the renderer.
void TESObjectCELL::PerformCellNodeAttach(TESObjectREFR* a_ref, NiNode* a_parent)
{
    AutoMemContext context(kCellMemoryContext);
    if (a_ref && a_ref->GetNiNode()) {
        EnterReferenceListLock();
        NiAVObject* const object = a_ref->GetNiNode();
        if (a_parent) {
            a_parent->AttachChild(object, true);
            if (a_parent == GetStaticNode(GetCell3D())) {
                GetScenePortalGraph()->StageAlwaysRenderChildRemove(object);
            } else if (!a_parent->AsMultiBoundNode()) {
                AttachObjectToMultibounds(a_ref, true, false);
            }
        } else {
            if (object->parent) {
                object->parent->DetachChild2(object);
            }
            AttachObjectToMultibounds(a_ref, true, false);
        }

        Actor* const actor = a_ref->formType == FormType::ActorCharacter ? static_cast<Actor*>(a_ref) : nullptr;
        // NOTE: original asks for the 3D twice and tests the second answer only here. With a parent, a null one gets this far; without a parent it was already used above
        if (actor && actor != g_actor31df300 && object && !actor->IsDead(false)) {
            REFR_LIGHT* const light = a_ref->GetLight();
            if (light) {
                ShadowSceneNode* const scene = g_shadowSceneNode;
                scene->AddLight(light->light, true);
                actor->Function6d7510(scene);
            }
        }
        ShadowSceneNode* const scene = g_shadowSceneNode;
        scene->AttachObjectToList(a_ref->Get3D2(), false);
        ExitReferenceListLock();
    }
}
