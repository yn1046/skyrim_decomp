// Source exposure: mixed (merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: adapted from the merged bshavok/hkbHandIkDriver_afac10.cpp, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-root-includes.json
// The recipe names the older compiler that the Havok library was built with.
// 0xb11580 hkbHandIkModifier::Activate
// Adapted bodies: hkbHandIkModifier::Activate, after the merged 0xafac10
#include "hkbHandIkModifier_b11580.h"

// Gives each hand cleared working data and looks up the place on the character that the hand is attached to.
void hkbHandIkModifier::Activate(NodeFinder_b1eb60& a_finder)
{
    ResizeElements(internalHandsData, hands._size);
    // The game sets whole elements to zero, also the vtable pointers of their handles; nothing below makes a virtual call on a handle.
    ClearWords(internalHandsData._data, hands._size * sizeof(InternalHandData));

    for (int i = 0, numHands = hands._size; i < numHands; ++i) {
        // An empty handle is not all zero: its last member is -1.
        internalHandsData[i].handle.clear();
        a_finder.FindByName(hands[i].GetName(), internalHandsData[i].handle);
    }
}
