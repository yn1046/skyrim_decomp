// Source exposure: mixed (the pinned image listing; the sources of the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the headers
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x2d9100 TESObjectCELL::AddAnimatedRef
// Adapted bodies: none
#include "TESObjectCELL_2d9100.h"

// Keeps account of a reference of a loaded cell whose 3D is a node, and of one whose object is large.
// guess: going by the name of the function, a 3D that is a node counts as one that moves.
void TESObjectCELL::AddAnimatedRef(ObjectRefHandle a_ref)
{
    AutoMemContext     context(kCellMemoryContext);
    ObjectRefHandlePtr ref(a_ref);
    if (loadedData && ref && ref->Get3D2()) {
        if (ref->Get3D2()->AsNode()) {
            loadedData->unk040.AddUnique(a_ref);
        }
        if (ref->GetObjectReference()->Function277a80() > kLargeObjectRadius) {
            loadedData->unk030.AddHead(a_ref);
        }
    }
}
