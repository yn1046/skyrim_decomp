// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0x2fa390 Function2fa390
// Adapted bodies: none
#include "FreeFunction_2fa390.h"

// Converts a game transform into a Havok transform by copying rotation columns into column-major storage and scaling the translation.
hkTransform_2fa390 Function2fa390(const NiTransform_2fa390& a_transform)
{
    hkTransform_2fa390 result;
    result.rotation.Set(a_transform.rotate);
    result.translation = ToHavok_2fa390(a_transform.translate);
    return result;
}
