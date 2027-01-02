// Source exposure: mixed (community headers; merged units; the pinned image listing; the sibling symbol map and CrashLogger PDB names through the included headers).
// Code origin: adapted from the merged constructor 0xc56ad0 of the same class, checked against the pinned image; Havok code, built with the older compiler.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-root-includes.json
// 0xc56970 hkpExtendedMeshShape::ShapesSubpart::ShapesSubpart
// Adapted bodies: hkpExtendedMeshShape::ShapesSubpart::ShapesSubpart and AppendDefaults, from reconstruction/bshavok/hkpExtendedMeshShape_c56ad0.cpp (CC0-1.0); IsNear3, from reconstruction/bsmain/TES_1a7030.h.
#include "hkpExtendedMeshShape_c56970.h"

// Makes a subpart of an extended mesh from child shapes that share one translation and are not rotated.
// It holds a reference to each shape for as long as it lives.
hkpExtendedMeshShape::ShapesSubpart::ShapesSubpart(hkpShape* const* a_shapes, int a_count, const hkVector4f& a_translation) :
    Subpart(kShapesSubpart),
    translation(a_translation)
{
    auto* children = AppendDefaults(childShapes, a_count);
    for (int i = 0; i < a_count; ++i) {
        children[i] = a_shapes[i];
    }

    rotation = g_vector19ba510;

    const bool hasTranslation = !IsNear3(a_translation.m_quad, g_vector19ba670.quad);
    SetPlacementFlags(translation, hasTranslation ? kHasTranslation : 0);
}
