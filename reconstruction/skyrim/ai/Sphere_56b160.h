// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers, CrashLogger PDB names and the sibling symbol map through the included header; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// CalculateSupport: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_sphere1, a_sphere2, a_direction: GUESS(low)
// Sphere: from skyrim/ai/Sphere_566800.h, labelled there
#pragma once

#include "Sphere_566800.h"

namespace CombatMathUtilities
{
// Support point of the difference of two spheres, instantiated once in Sphere_56b160.cpp; compared: 0x56b160.
extern template NiPoint3 CalculateSupport(const Sphere& a_sphere1, const Sphere& a_sphere2, const NiPoint3& a_direction);
}  // namespace CombatMathUtilities
