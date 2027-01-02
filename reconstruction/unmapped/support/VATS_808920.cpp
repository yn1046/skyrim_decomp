// Source exposure: mixed (CrashLogger PDB names; community declarations; existing reconstructed declarations; the pinned image listing; sibling resemblances reported by the origin check).
// Code origin: original reconstruction from the pinned image listing; the test of the command is adapted from the merged unit unmapped/support/Owner808850.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast.json
// Recipe reason: the distance tests and the test of the camera time match only under the fast floating-point recipe.
// Adapted bodies: VATS::Function808850 from the merged unit unmapped/support/Owner808850.cpp, which compares it as a member of a stand-in owner
// 0x808920 VATS::Function808920
#include "VATS_808920.h"

// Sets the action that the kill camera is at; without commands that is the hit.
// A command that needs no projectile: from the shoot action it goes to the hit when the attacker is not drawing back
// or swinging, or when the target is dead. At the hit and with no camera time left it also runs through the queued
// shots of earlier actions.
// Any other command: a projectile in flight turns shoot into fly. The hit follows when both projectiles are gone, when
// only the second one is left, when there are two but no shot, when the shot of two is a hit shot already, or when one
// of them is nearer to the target than the setting and the y part of the upper bound of the target together.
// NOTE: original reads the target of a_command before it tests the command for null.
void VATS::Function808920(const VATSCommand* a_command)
{
    if (commandList.count == 0) {
        g_cameraAction3252a58 = kHit;
        return;
    }
    const BSPointerHandleSmartPointer<HandleManager17ebe0<TESObjectREFR>> target(a_command->targetHandle);
    if (Function808850(a_command)) {
        if (g_cameraAction3252a58 == kShoot) {
            if ((attacker->GetAttackState() != kDraw && attacker->GetAttackState() != kSwing) || (target && target->IsDead(false))) {
                g_cameraAction3252a58 = kHit;
            }
            if (g_cameraAction3252a58 == kHit && cameraTime == 0.0f) {
                bool advanced = true;
                while (advanced && cameraShot && g_cameraAction3252a58 > cameraShot->cameraAction) {
                    advanced = AdvanceCameraShot();
                }
            }
        }
    } else {
        if (killProjectile && g_cameraAction3252a58 == kShoot) {
            g_cameraAction3252a58 = kFly;
        }
        if (!killProjectile && !killProjectile2) {
            if (g_cameraAction3252a58 == kFly) {
                g_cameraAction3252a58 = kHit;
            }
        } else if (!killProjectile || (killProjectile2 && !cameraShot)) {
            g_cameraAction3252a58 = kHit;
        } else if (killProjectile2 && cameraShot->cameraAction == kHit) {
            g_cameraAction3252a58 = kHit;
        } else if (target) {
            const NiPoint3     difference = target->data.location - killProjectile->data.location;
            const std::int32_t range = g_hitRangeSetting20a5538.GetInteger();
            const float        distance = Length(difference);
            if (distance < range + target->GetBoundMax().y) {
                g_cameraAction3252a58 = kHit;
            } else if (killProjectile2) {
                const NiPoint3     secondDifference = target->data.location - killProjectile2->data.location;
                const std::int32_t secondRange = g_hitRangeSetting20a5538.GetInteger();
                const float        secondDistance = Length(secondDifference);
                // NOTE: original writes the action in both cases.
                g_cameraAction3252a58 = secondDistance < secondRange + target->GetBoundMax().y ? kHit : g_cameraAction3252a58;
            }
        }
    }
}
