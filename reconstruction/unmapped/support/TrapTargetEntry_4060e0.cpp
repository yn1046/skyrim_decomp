// Source exposure: mixed (community headers; merged units; the pinned image listing).
// Code origin: adapted from the merged unmapped/support/FreeFunction_405eb0.cpp; checked against the pinned image
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x4060e0 TrapTargetEntry::SendTrapHitStart
// Adapted bodies: TrapTargetEntry::SendTrapHitStart, from Function405eb0 in unmapped/support/FreeFunction_405eb0.cpp (MIT)
#include "TrapTargetEntry_4060e0.h"
#include "TrapEntry_405e60.h"

// Tells the scripts that the trap has started to hit this target; does nothing if a_started is false or the target is gone.
void TrapTargetEntry::SendTrapHitStart(TrapEntry* a_trap, bool a_started)
{
    if (!a_started) {
        return;
    }

    const ObjectRefHandle    targetHandle = handle;
    const ObjectRefHandlePtr target(targetHandle);
    if (target) {
        const hkpRigidBody* const body = a_trap->collidable->GetRigidBody();
        hkVector4                 velocity;
        hkVector4                 position;
        GetHitVelocityAndPosition(a_trap, &velocity, &position);

        const std::uint32_t            motionType = body ? body->motion.type : hkpMotion::kInvalid;
        const ObjectRefHandle          trapHandle = a_trap->handle;
        const ObjectRefHandlePtr       trap(trapHandle);
        const bool                     initialHit = (flags & kInitialHit) != 0;
        const std::uint32_t            hitMaterial = material;
        ScriptEventSourceHolder* const events = GetScriptEventSourceHolder();
        const TESTrapHitEvent          event{ trap, target, TESTrapHitEvent::kStart, velocity, position, hitMaterial, motionType, initialHit };
        events->trapHitSource.SendEvent(&event);
    }
}
