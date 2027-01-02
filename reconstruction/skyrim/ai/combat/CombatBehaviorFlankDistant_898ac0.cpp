// Source exposure: mixed (the pinned image listing; the image's run-time type information; the public Fallout 4 sibling decompilation; community declarations, GPL-3.0 CommonLibSSE fork declarations, sibling code of the public Fallout: New Vegas and Fallout 3 decompilations and CrashLogger PDB names through the included combat headers).
// Code origin: adapted from the cited sibling body, checked against and completed from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Names as labelled in the header.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x898ac0 CombatBehaviorFlankDistant::Enter
// CI hash: 0x898ac0 ?Enter@CombatBehaviorFlankDistant@@QEAAXXZ
// Adapted bodies: CombatBehaviorFlankDistant::Enter follows the steps of CombatBehaviorWithdraw::Initialize in the cited Fallout 4 sibling, read after the first draft. From the included headers, credited there: CombatPathUtilities::CreateGenericPath and CombatPathDestinationLocation::CombatPathDestinationLocation (CombatPathT_8835e0.h), NiPointer::~NiPointer and NiPointer::operator=(T*) (gamebryo/nimain/NiPointer.h), NiRefObject::NiRefObject and NiRefObject::DecRefCount after CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp (MIT, gamebryo/nimain/NiRefObject.h)
// CombatActorLock::CombatActorLock and CombatActorRef: from the included CombatController.h, credited there; the release of a reference to an actor comes through the merged skyrim_shared/refs/BSHandleRefObject.h, whose own lines credit it
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:833 (CombatBehaviorWithdraw::Initialize; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:693 (CombatPathUtilities::CreateGenericPath; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140840000_9_f4_mnipoint3copy-nipoint3.cpp:636 (CombatPathDestinationLocation::CombatPathDestinationLocation; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1410e0000_1_f5_mbsuntypedpointerhandle-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp:229 resembles CombatAimController::operator new (operatornew) (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsmenu/debugtext_ob1_variant.cpp:1535 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:2513 (similar body: NiPointer::~NiPointer)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bsshader/shadowscenenode.cpp:72 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 61 there)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004c0000_o2_2.cpp:1754 (similar body: NiPointer::operator=(const NiPointer&); operator=(T*) is at line 1746 there)
#include "CombatBehaviorFlankDistant_898ac0.h"

// Starts a path around the target that keeps away from it, or fails while an animation drives the actor.
void CombatBehaviorFlankDistant::Enter()
{
    // The cost of passing by the target.
    constexpr float kAvoidTargetCost = 10.0f;
    // The flag of the request that the flanking path sets; what it selects is not known.
    constexpr std::uint32_t kFlankRequestFlag = 2;
    constexpr std::uint32_t kPathSpeed = 3;
    constexpr std::uint32_t kAimPriority = 5;

    const CombatActorLock attacker(CurrentController()->GetAttacker());
    if (!IsMovementAnimationDriven(attacker.actor)) {
        const CombatActorLock target(CurrentController()->GetTarget());
        const float           distance = Function8f20c0(attacker.actor, target.actor);

        const CombatPathDestinationLocation destination(target.actor->GetWorldLocation(), g_float19675c0);
        const CombatPathSearch              search;
        path = CombatPathUtilities::CreateGenericPath(
            attacker.actor, CombatPathingGoalPolicyFlankDistant(g_zeroPoint331c458, distance), search, destination, kPathSpeed);
        path->GetPathingRequest()->flags |= kFlankRequestFlag;
        path->AddAvoidNode(BSPathingAvoidNode(target.actor->position, distance, kAvoidTargetCost, BSPathingAvoidNode::AVOID_NODE_TYPE::kPoint));
        path->Start();
        aimController = new CombatDisableAimController(CurrentController(), kAimPriority);
    } else {
        FailCurrentBehavior();
    }
}
