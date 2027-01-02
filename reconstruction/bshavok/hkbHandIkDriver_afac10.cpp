// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names; through the included headers, the sources named there; the New Vegas sibling, by the similarity check only).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-root-includes.json
// 0xafac10 hkbHandIkDriver::setup
// Adapted bodies: none.
#include "hkbHandIkDriver_afac10.h"

// Makes one entry for each described hand and looks up the bone of each.
void hkbHandIkDriver::setup(NodeFinder_b1eb60& a_finder, const hkbHandIkDriverInfo& a_info)
{
    const hkArray<hkbHandIkDriverInfo::Hand>& descriptions = a_info.hands;
    const int numHands = descriptions._size;
    hkArray<HandData>& states = hands;
    ResizeElements(states, numHands);
    // NOTE: original: the zeros also go over the tables of the handles that were just constructed.
    ClearWords(states._data, numHands * sizeof(hkbHandIkDriver::HandData));

    for (int i = 0; i < numHands; ++i) {
        states._data[i].target.clear();
        a_finder.FindByName(descriptions._data[i].GetName(), states._data[i].target);
    }
    isInitialized = true;
}
