// Source exposure: mixed (the Fallout 3 sibling decompilation; community headers; CrashLogger PDB names; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f3_decomp@f5bac1b5 (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_00900000_od.cpp:104
// bhkRigidBody, bhkRigidBody::GetAabbWorldspace, a_outAabb, hkpShape, hkTransform, hkAabb: from bshavok/bhkRigidBody.h, labelled there
// hkpLinkedCollidable: from bshavok/hkpWorldObject_b5dc00.h, labelled there
// GetShape: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// kAabbTolerance, a_collidable, a_body, transform, collidable, shape, low, high: GUESS(low)
#pragma once

#include "bhkRigidBody.h"

// The margin around a shape's box, and the distance of the stand-in corners from the body's origin on each axis; in physics units.
constexpr float kAabbTolerance = 0.001f;

// The two getters are free functions because the classes they read are declared in headers shared with other units.

// The shape in the collision data, or null if it holds none.
inline const hkpShape* GetShape(const hkpLinkedCollidable* a_collidable)
{
    return static_cast<const hkpShape*>(a_collidable->m_shape);
}

// The shape of the wrapped Havok body, or null without a body or a shape.
inline const hkpShape* GetShape(const bhkRigidBody* a_body)
{
    const hkpLinkedCollidable* collidable = a_body->GetCollidable();
    return collidable ? GetShape(collidable) : nullptr;
}
