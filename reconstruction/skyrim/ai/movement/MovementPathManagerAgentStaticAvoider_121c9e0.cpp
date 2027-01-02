// Source exposure: mixed (as in the header: community declarations and sibling code through the included headers).
// Code origin: original reconstruction from the pinned image listing; the bodies under Adapted bodies come through the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Names as labelled in the header.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x121c9e0 MovementPathManagerAgentStaticAvoider::Update
// CI hash: 0x121c9e0 ?Update@MovementPathManagerAgentStaticAvoider@@UEAAXAEBUMovementPathManagerUpdateData@@AEAVMovementPathManagerAgentReturnData@@@Z
// BSTSmallArray::data: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the adapted body, via bscore/BSTSmallArray_7dd8c0.h
// Adapted bodies: BSTSmartPointer copy constructor and destructor with BSTSmartPointerIntrusiveRefCount (via bscore/BSTSmartPointer_194880.h, after bsscript/SkyrimVM_9d7450.h); BSTSmallArray::data (momusdigital/f4_decomp@ac7151ed, the first sibling file below, via bscore/BSTSmallArray_7dd8c0.h); NiPoint3::operator-=, operator+=, operator* and Unitize in the form of CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f90000_6_f4.cpp:132
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nicollision/nihalfspacebv.cpp:176 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005c0000_o2.cpp:25372 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:113 resembles NiPoint3::operator-= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e include/NiPoint3.h:36 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 include/NiPoint3.h:16 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:112 resembles NiPoint3::operator+= (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/bsshaderlightingproperty.cpp:48 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bsshader/bsshaderlightingproperty.cpp:417 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed include/NiPoint3.h:105 resembles NiPoint3::operator* (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_005c0000_o2.cpp:16789 resembles NiPoint3::Unitize (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140960000_9_f4.cpp:252 resembles NiPoint3::Unitize (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142540000_4_f4_mbstarrayheap-bstarray-nipoint3copy.cpp:73 resembles BSPathingAvoidNode::BSPathingAvoidNode (found by the similarity check after the draft; not opened; nothing was adapted from it; CC0-1.0)
#include "MovementPathManagerAgentStaticAvoider_121c9e0.h"

// Reports a mover that does not get on, and marks the place ahead of it as one to keep away from.
void MovementPathManagerAgentStaticAvoider::Update(const MovementPathManagerUpdateData& a_data, MovementPathManagerAgentReturnData& a_result)
{
    a_result.result = MovementPathManagerAgentReturnData::AGENT_CONTINUE;
    if (a_data.unk04 != 0) {
        return;
    }
    NiPoint3 goal;
    movementState->DoGetLocation(goal);
    if (registerInterface) {
        if (IMovementQueryDeltas* const deltas = static_cast<IMovementQueryDeltas*>(registerInterface->GetInterface(g_name3350af0))) {
            deltas->GetPredictedLocation(goal);
        }
    }
    NiPoint3 current;
    movementState->DoGetLocation(current);
    progress.Function1250ec0(goal, current, a_data.time);
    if (unkB8 == 0 && errorTimeThreshold < progress.field1C) {
        const float error = progress.field20;
        const float acceptableError = progress.field28 * g_fAcceptableErrorRatio20d4468.data.f;
        if (error > acceptableError) {
            if (progress.field28 > errorDistanceThreshold) {
                a_result.result = MovementPathManagerAgentReturnData::AGENT_FAILED_NO_PATH;
                NiPoint3 direction = goal;
                direction -= current;
                direction.Unitize();
                NiPoint3 point = goal;
                point += direction * request->actorRadius;
                avoidNodes.Add(BSPathingAvoidNode(point, request->actorRadius, g_fDefaultAvoidNodeCost20d4480.data.f));
                if (g_bStaticAvoidanceTriggerMovementBlocked20d4408.data.b && registerInterface) {
                    if (IMovementMessageInterface* const messages = static_cast<IMovementMessageInterface*>(registerInterface->GetInterface(g_messageInterfaceName3350a40))) {
                        messages->SendMessage(MovementManager::instance->movementBlockedMessage);
                    }
                }
                BSPathingLocation location;
                movementState->DoGetPathingLocation(location);
                a_result.location = BSPathingLocation(point, location);
                a_result.radius = g_fDefaultStaticAvoidNodeRadius20d4498.data.f;
            } else {
                a_result.result = MovementPathManagerAgentReturnData::AGENT_FAILED;
            }
        }
    }
}
