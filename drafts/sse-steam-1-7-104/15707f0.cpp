// Near miss: 55.91% | register-schedule
// Source exposure: mixed (community headers; sibling sources through the included shared header; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class views follow the community headers.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x15707f0 BSOrderedNode::Function15707f0
// Adapted bodies: none
#include "include/15707f0/BSOrderedNode_15707f0.h"

// Moves the node's own static bound to world space, when the node has one and keeps its bound fixed.
void BSOrderedNode::Function15707f0()
{
    if (GetFlag(kFixedBoundBit) && useStaticBound) {
        worldBound.Update(orderedBound, world);
    }
}
