// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers, CrashLogger PDB names and the sibling symbol map through the included header; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140940000_0_f2.cpp:6
// 0x56b160 CombatMathUtilities::CalculateSupport
// Adapted bodies: CalculateSupport for two shapes, a template of the included header
#include "Sphere_56b160.h"

// Farthest point of the first sphere along the direction, minus the farthest point of the second sphere against it.
// The overlap test for two spheres builds its simplex from these points.
template NiPoint3 CombatMathUtilities::CalculateSupport(const Sphere& a_sphere1, const Sphere& a_sphere2,
                                                        const NiPoint3& a_direction);
