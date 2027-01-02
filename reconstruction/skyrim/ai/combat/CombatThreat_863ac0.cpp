// Source exposure: mixed (pinned image listing, CrashLogger PDB names and shared headers with community declarations and sibling credits).
// Code origin: reconstruction from the pinned listing with the shape declarations and small constructors based on the merged units credited below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x863ac0 CombatThreat::PredictPath
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14080ec30.cpp:343 resembles Scale (found by check_origin, not opened or used, CC0-1.0)
// Community source: CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT), via NiPoint3_2dfa60.h
// Adapted bodies: Line863ac0 and Sphere863ac0 constructors follow skyrim/ai/combat/CombatAreaRadius_80e900.h (MIT). Scale follows NiPoint3::operator* in gamebryo/nimain/NiPoint3_2dfa60.h (MIT) with the scalar first.
// CI hash: 0x863ac0 ?PredictPath@CombatThreat@@QEAA_NMPEAUAnyShape@@@Z
#include "CombatThreat_863ac0.h"

// Predict the volume swept by the moving threat over this time interval.
// The return value is always true, even if the CRT rejects a null destination.
bool CombatThreat::PredictPath(float a_time, AnyShape* a_path)
{
    constexpr float kConeSpread = 0.174532935f;  // ten degrees in radians
    NiPoint3 move = Scale(a_time, cachedLinearVelocity);
    if (spread > 0.0f) {
        if (reach > 0.0f) {
            NiMatrix3 rotation;
            rotation.BuildFromAnglesZYX(angle.z, angle.y, angle.x);
            NiPoint3 direction = rotation * Scale(reach, g_forward20ced58);
            if (spread > kConeSpread) {
                Cone863ac0 shape(location, direction, radius, radius + sinf(spread) * reach);
                Store(a_path, Moving863ac0<Cone863ac0, g_movingCone32049b0>(shape, move));
            } else {
                Capsule863ac0 shape(location, direction, radius);
                Store(a_path, Moving863ac0<Capsule863ac0, g_movingCapsule32049b4>(shape, move));
            }
        } else if (spread > kConeSpread) {
            Store(a_path, Cone863ac0(location, move, radius, radius + sinf(spread) * sqrtf(move.SqrLength())));
        } else {
            Store(a_path, Capsule863ac0(location, move, radius));
        }
    } else {
        Store(a_path, Moving863ac0<Sphere863ac0, g_movingSphere32049a8>(location, radius, move));
    }
    return true;
}
