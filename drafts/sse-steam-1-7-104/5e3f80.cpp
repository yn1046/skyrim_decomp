// Near miss: 100.0% | other
// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; f3_decomp and CommonLibSSE, only named by the origin check; community headers; merged headers of this repository; the pinned image listing).
// Code origin: the function follows the cited sibling function, whose matrices have four entries in a row; the rest comes from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x5e3f80 Context5e50c0::GetScore
// Adapted bodies: GetScore, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c80000_6_f2.cpp:72
// kBestDistance, kGreatestDistance, kScorePerUnit, offset, distance, distanceScore, rotation, inverse, side: GUESS(low)
#include "include/5e3f80/Context5e50c0_5e3f80.h"

// The distance with the best score, and the one from which on a place has the score zero.
constexpr float kBestDistance = 250.0f;
constexpr float kGreatestDistance = 500.0f;
// One divided by the best distance.
constexpr float kScorePerUnit = 0.004f;

// How good a place is: best straight ahead at the best distance, worse to the sides and when it is nearer or farther.
// Places behind and places that are too far away have the score zero.
float Context5e50c0::GetScore(const NiPoint3& a_point) const
{
    NiPoint3 offset = a_point - position;
    const float distance = std::sqrt(offset.SqrLength());
    float distanceScore;
    if (distance < kBestDistance) {
        distanceScore = distance * kScorePerUnit;
    } else if (distance < kGreatestDistance) {
        distanceScore = (kGreatestDistance - distance) * kScorePerUnit;
    } else {
        distanceScore = 0.0f;
    }
    NiMatrix3 rotation;
    rotation.MakeZRotation(heading);
    // NOTE: original inverts the rotation here and then does not use the inverse
    NiMatrix3 inverse;
    inverse = rotation.Inverse();
    // from here on the offset is a direction as seen from the heading, with y straight ahead
    offset = rotation.TransposeMultiply(offset);
    offset.Unitize();
    const float side = 1.0f - std::fabs(offset.x);
    return side * side * distanceScore * ((offset.y + 1.0f) * 0.5f);
}
