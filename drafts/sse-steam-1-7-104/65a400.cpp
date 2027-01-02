// Near miss: 100.0% | other
// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; community declarations; merged headers of this repository; setting names in the image; the pinned image listing).
// Code origin: the order of the steps follows the cited sibling function, which does more in that game; the rest is original, from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x65a400 Main::Function65a400
// Adapted bodies: Function65a400, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140d3dc10.cpp:694 (Main::SetupShadowFocus)
// maxDistance, direction, nearby, near, last, object: GUESS(low)
#include "include/65a400/Main_65a400.h"

// Picks what gets a focus shadow, a shadow map of its own, in this frame: the player first and then the actors near the
// player, the nearest first, until all maps are given out or the actors are too far away.
void Main::Function65a400()
{
    if (g_array33d3e80.QSize()) {
        g_array33d3e80.Clear();
    }
    if (g_count20d6814 == 0) {
        return;
    }
    if (g_player3230778->Get3D1(false) && !(g_player3230778->Get3D1(false)->flags & NiAVObject::kHidden)) {
        Function6623e0(g_player3230778->Get3D1(false), 0.0f);
    }
    if (g_nearby32307a0.QSize() != 0) {
        const float maxDistance = g_fMaxFocusShadowMapDistance20d9190.data.f * g_fMaxFocusShadowMapDistance20d9190.data.f;
        // NOTE: original asks for the direction in which the player moves and then does not use it
        NiPoint3 direction(0.0f, 0.0f, 0.0f);
        g_player3230778->actorState.Function11d5f80(direction, true);
        const BSTArray<Nearby65fda0, BSTArrayHeapAllocator>& nearby = g_nearby32307a0;
        for (auto near = nearby.Begin(), last = nearby.End(); near != last; ++near) {
            if (!((*near).distance < maxDistance) || g_array33d3e80.QSize() >= g_count20d6814) {
                break;
            }
            const ObjectRefPtr object((*near).object);
            if (object) {
                Function6623e0(object->Get3D2(), (*near).distance);
            }
        }
    }
}
