// Source exposure: mixed (community headers; CrashLogger PDB names; merged units; the pinned image listing; through bshavok/hkaSplineCompressedAnimation_c4ca40.h, the sources named there).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkaSplineCompressedAnimation, SampleIndividualTransformTracks, hkQsTransform, ClampToUnit, ClampIndex: from bshavok/hkaSplineCompressedAnimation_c4ca40.h and its includes, labelled there
// SetZero, a_transform: GUESS(low)
#pragma once

#include <intrin.h>

#include "bshavok/hkaSplineCompressedAnimation_c4ca40.h"

// Sets the translation, the rotation and the scale to zero.
inline void SetZero(hkQsTransform& a_transform)
{
    // Havok vectors are four-float SSE values, written as a whole.
    const __m128 zero = _mm_setzero_ps();  // four zero lanes
    reinterpret_cast<__m128&>(a_transform.translation) = zero;
    reinterpret_cast<__m128&>(a_transform.rotation) = zero;
    reinterpret_cast<__m128&>(a_transform.scale) = zero;
}
