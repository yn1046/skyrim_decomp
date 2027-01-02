// Source exposure: mixed (the pinned image listing; the sources of the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the headers
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x2da8d0 TESObjectCELL::GetMultiBoundNode
// Adapted bodies: none
#include "TESObjectCELL_2da8d0.h"

// The node of a multibound reference of a loaded cell; it is made when the reference has none yet.
BSMultiBoundNode* TESObjectCELL::GetMultiBoundNode(ObjectRefHandle a_ref)
{
    ObjectRefHandlePtr ref(a_ref);
    if (!loadedData || !ref || (ref->GetObjectReference() != g_multiBoundBase31df240 && ref->GetObjectReference() != g_multiBoundBase31df250)) {
        return nullptr;
    }
    NiPointer<BSMultiBoundNode> node;
    if (!GetMultiboundRefMap()->GetAt(a_ref, node) || !node) {
        node = AddMultiBoundRef(a_ref, false);
    }
    return node;
}
