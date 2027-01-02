// Source exposure: mixed (the Fallout 3 sibling decompilation; community headers; CrashLogger PDB names; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f3_decomp@f5bac1b5 (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1058bb0 bhkRigidBody::GetAabbWorldspace
// Adapted bodies: bhkRigidBody::GetAabbWorldspace (an unnamed function there), GetShape (Object::GetShape and ShapePtr::Get there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00900000_od.cpp:104
#include "bhkRigidBody_1058bb0.h"

// Gets the body's bounding box in world space. Without a shape, two corners close to the body's origin stand in for it.
void bhkRigidBody::GetAabbWorldspace(hkAabb& a_outAabb)
{
    hkTransform transform;
    GetTransform(transform);

    const hkpShape* shape = GetShape(this);
    if (shape) {
        shape->GetAabbImpl(transform, kAabbTolerance, a_outAabb);
        return;
    }

    // The stand-in corners in body space; Havok vectors are four-float SSE values.
    const __m128 low = _mm_setr_ps(-kAabbTolerance, -kAabbTolerance, -kAabbTolerance, 0.0f);  // x, y, z and an unused lane
    const __m128 high = _mm_setr_ps(kAabbTolerance, kAabbTolerance, kAabbTolerance, 0.0f);    // x, y, z and an unused lane
    // Each corner is rotated and moved into world space.
    // NOTE: original does not sort them again, so a turned body can get a min above its max.
    VectorTransforms::TransformPoint_aa71c0(&a_outAabb.min, &transform, &low);
    VectorTransforms::TransformPoint_aa71c0(&a_outAabb.max, &transform, &high);
}
