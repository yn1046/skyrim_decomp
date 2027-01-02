// Source exposure: mixed (community headers; merged units; the pinned image listing; the sibling symbol map and CrashLogger PDB names through the included headers).
// Code origin: adapted from the merged constructor 0xc56ad0 of the same class, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// hkpExtendedMeshShape, ShapesSubpart, Subpart, hkpShape, hkArray, hkRefPtr, hkVector4, hkVector4f: declared and labelled in the included headers
// g_vector19ba510, g_vector19ba670: the identity rotation and the zero vector, from the included hkReferencedObject_af3a50.h
// g_absMask, g_equalTolerance: GUESS(low); as in hkpMouseSpringAction_b99d80.h
// AppendDefaults, IsNear3, a_array, a_count, a_first, a_second, a_shapes, a_translation: GUESS(low)
// SetPlacementFlags, a_flags, kShapesSubpart, kPlacementTag, kHasTranslation, kCoordinateBits: GUESS(low)
// children, hasTranslation, distance, isNear, oldSize, storage: GUESS(low)
#pragma once

#include "hkpExtendedMeshShape_c56dc0.h"

extern const __m128    g_absMask;           // data at 0x17f3db0, all bits but the sign
extern const __m128    g_equalTolerance;    // data at 0x17f4250, 0.001 in every component

// The type of a subpart that is made of shapes; a subpart made of triangles has type 0.
constexpr std::int8_t kShapesSubpart = 1;

// The placement flag of a subpart whose shapes are moved away from the origin.
constexpr std::uint32_t kHasTranslation = 1;

// Writes the placement flags of a subpart into the spare fourth component of its translation.
inline void SetPlacementFlags(hkVector4f& a_translation, std::uint32_t a_flags)
{
    constexpr std::uint32_t kPlacementTag = 0x3F000000;  // the bit pattern of 0.5, so that the component stays an ordinary float
    a_translation.m_quad.m128_u32[3] = kPlacementTag | a_flags;
}

// Whether two points agree in x, y and z, within the tolerance.
inline bool IsNear3(const __m128& a_first, const __m128& a_second)
{
    constexpr int kCoordinateBits = 7;  // x, y and z without the fourth component
    const __m128 distance = _mm_and_ps(_mm_sub_ps(a_first, a_second), g_absMask);  // differences without their signs
    const __m128 isNear = _mm_cmple_ps(distance, g_equalTolerance);  // compares all components at once
    return (_mm_movemask_ps(isNear) & kCoordinateBits) == kCoordinateBits;  // one bit per component
}

// Adds default-constructed elements to the end of an array and returns the first of them.
template <class T>
// forced inline: Havok declares the small helpers of its arrays so, as the merged bshavok/HavokArrayCopy.h has them
__forceinline T* AppendDefaults(hkArray<T>& a_array, int a_count)
{
    const int oldSize = a_array._size;
    a_array.reserve(oldSize + a_count);
    T* storage = a_array._data + a_array._size;
    for (int i = 0; i < a_count; ++i) {
        new (&storage[i]) T();
    }
    a_array._size += a_count;
    return a_array._data + oldSize;
}
