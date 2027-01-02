// Source exposure: mixed (the pinned image listing and its run-time type information; the public sibling decompilation, community declarations and CrashLogger PDB names, through merged units; the sources of the included headers).
// Code origin: reconstructed from the pinned image listing with adapted bodies as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x85cce0 CombatPathingGoalPolicyFindTargetLocation::Init
// CI hash: 0x85cce0 ?Init@CombatPathingGoalPolicyFindTargetLocation@@QEAAXPEAVCombatNavmeshSearch@@@Z
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141bf0000_a_f2.cpp:8 (NiPoint3::operator- and Dot, by way of the merged gamebryo/nimain/NiPoint3_f274e0.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e5bbe0.cpp:471 (BSTSmartPointer::reset, by way of the merged bscore/BSTSmartPointer_739a40.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424d0000_f_f5_mbstarrayheap-bstarray-nipoint3ops-nipoint3.cpp:172 resembles GetSquaredDistance (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1406dbfd0.cpp:249 resembles BSPathingLocation::SetClientData (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1411eeac0.cpp:67 resembles BSPathingGoal::SetGoalRadius (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_8_f4_mbstarray-nipoint3copy-nipoint3.cpp:104 resembles BSPathingAvoidNodeArray::BSPathingAvoidNodeArray (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies: BSPathingLocation::GetClientData and SetClientData and BSPathingGoal::SetGoalKind as in the merged skyrim/ai/BGSProcedurePatrol_47a880.h; GetSquaredDistance follows the merged skyrim/ai/combat/CombatTargetLocationSearch_858f30.h; BSTArray::Begin, End, Remove and Clear run from bscore/BSTArray_ce0a20.h, BSTSmartPointer from bscore/BSTSmartPointer_739a40.h, NiPointer from gamebryo/nimain/NiPointer_2df840.h, NiPoint3 from gamebryo/nimain/NiPoint3_f274e0.h and BSPointerHandle from skyrim_shared/refs/BSPointerHandle_4792c0.h, each credited there (CC0-1.0, MIT)
// start, goal, current, nodes, position, created, node, query: GUESS(low)
#include "CombatPathingGoalPolicyFindTargetLocation_85cce0.h"

// Readies the policy for a search. When the target is near and the search of target locations can work from here, the path
// may end anywhere around the goal, facing it, and keeps away from the target's place and from the samples kept for the
// target. Otherwise the policy lets its location search go and works as its base does.
void CombatPathingGoalPolicyFindTargetLocation::Init(CombatNavmeshSearch* a_search)
{
    CombatPathingGoalPolicyStandard::Init(a_search);
    search = a_search;

    BSPathingStart& start = a_search->request->start;
    BSPathingGoal&  goal = a_search->request->goal;
    goal.ClearFacing();
    a_search->request->goal.SetGoalKind(BSPathingGoal::kGoalKindPoint);
    targetLocationSearch->Reset();

    if (!IsAtLeast(start.location.location, goal.location.location, fCombatTargetLocationMaxDistance.data.f) &&
        g_pathing31df208->Function4dab30(a_search->request->start.location, a_search->request->goal.location)) {
        if (targetLocationSearch->Function859230(a_search)) {
            a_search->request->goal.SetGoalKind(BSPathingGoal::kGoalKindUnk1);
            CombatPathingRequest* const current = a_search->request;
            current->goal.SetGoalRadius(fCombatTargetLocationPathingRadius.data.f);
            current->goal.SetPointToFace(goal.location.location, g_radiansPerDegree18121c8 * fCombatAngleTolerance.data.f, true);
            a_search->builder->result->unkA9 = true;

            if (!IsBeyond(start.location.location, targetLocationSearch->TargetLocation, targetLocationSearch->fDistance)) {
                return;
            }

            // The request gets a list of its own places to avoid, without the single places of an earlier search.
            BSPathingAvoidNodeArray* nodes = a_search->request->restrictions.avoidNodeArray.get();
            if (nodes) {
                auto position = nodes->Begin();
                while (position != nodes->End()) {
                    if ((*position).eType == BSPathingAvoidNode::AVOID_NODE_TYPE::kOnePlace) {
                        position = nodes->Remove(position);
                    } else {
                        ++position;
                    }
                }
            } else {
                const BSTSmartPointer<BSPathingAvoidNodeArray> created(new BSPathingAvoidNodeArray);
                a_search->request->restrictions.avoidNodeArray.reset(created.get());
                nodes = created.get();
            }

            BSPathingAvoidNode node;
            node.Point1 = targetLocationSearch->TargetLocation;
            node.Point2 = NiPoint3(0.0f, 0.0f, 0.0f);
            node.fRadius = targetLocationSearch->fDistance - a_search->request->actorAttributes.radius + fCombatTargetLocationAvoidNodeRadiusOffset.data.f;
            node.fCost = kAvoidCost;
            node.eType = BSPathingAvoidNode::AVOID_NODE_TYPE::kOnePlace;
            nodes->Add(node);

            SampleQuery85fa50 query(a_search->request->actor, targetLocationSearch->TargetLocation, nodes);
            g_combatManager3254a78->samples->Function85fa50(targetLocationSearch->uiTargetID, &query);
            return;
        }
        if (targetLocationSearch->eState == CombatTargetLocationSearch::kFailed) {
            a_search->state = CombatNavmeshSearch::State::kFailed;
        }
    }
    targetLocationSearch = nullptr;
}
