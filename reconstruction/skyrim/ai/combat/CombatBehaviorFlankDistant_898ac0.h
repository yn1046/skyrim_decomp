// Source exposure: mixed (the pinned image listing; the image's run-time type information; the public Fallout 4 sibling decompilation; community declarations, GPL-3.0 CommonLibSSE fork declarations, sibling code of the public Fallout: New Vegas and Fallout 3 decompilations and CrashLogger PDB names through the included combat headers).
// Code origin: adapted from the cited sibling body, checked against and completed from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations in the included CombatBehaviorThread.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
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
// The adapted body of Enter: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// The bodies of NiPointer::~NiPointer and NiPointer::operator=: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// The bodies of NiPointer::~NiPointer and NiPointer::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// CombatBehaviorFlankDistant, CombatPathingGoalPolicyFlankDistant, CombatDisableAimController: EXE_RTTI STANDIN; the node class CombatBehaviorTreeNodeObject<CombatBehaviorFlankDistant> calls the function from its own slot for entering
// CombatBehaviorFlankDistant::Enter: GUESS(low); as in the merged CombatBehaviorSavedData.h, which cannot be included here because it brings another NiPoint3
// CombatPathingGoalPolicyFlankDistant::CombatPathingGoalPolicyFlankDistant, unk00, unk0C, unk18: GUESS(low); the members as in CombatPathingGoalPolicyFlank_893e90.h, which cannot be included here because it brings another BSTSmartPointer
// CombatAimController, CombatAimController::CombatAimController, CombatAimController::operator new: EXE_RTTI STANDIN; as in the merged CombatPath.h, which cannot be included here because it declares CombatPath and CombatBehaviorController as well
// magicCaster, combatController, flags: CRASHLOGGER_PDB(59818@2026.10.24); as in CombatPath.h
// aimLocation, targetHandle, priority, ownerID: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in CombatPath.h
// Unk05, Unk06, Unk07, Activate, unk24, unk40, unk44: GUESS(low); as in CombatPath.h
// CombatDisableAimController::GetObjectType: as CombatObject::GetObjectType in the included headers
// IsMovementAnimationDriven: CRASHLOGGER_PDB(59818@2026.10.24); declared as a free function as in Context8b8b40_8b8b40.h
// Function8f20c0: GUESS(low); the recorded skyrim_shared/actors/Character_8f20c0 declares it without a result and with one object; here two actors are passed and the result is used
// path, aimController, kDisableFlags, g_zeroPoint331c458, g_float19675c0, a_subject, a_actor, a_target, a_start, a_distance, a_controller, a_priority, a_size: GUESS(low)
#pragma once

#include "CombatPathT_8835e0.h"

extern const NiPoint3 g_zeroPoint331c458;  // data at 0x331c458
extern const float    g_float19675c0;      // data at 0x19675c0, holds minus one

bool IsMovementAnimationDriven(const Actor* a_subject);  // callee at 0x687ac0, declared only

// The function at 0x8f20c0; its result is used as a distance here. Its recorded unit reads the first object only.
float Function8f20c0(Actor* a_actor, Actor* a_target);  // callee at 0x8f20c0

// Goes far enough past one side of a line.
// NOTE: the size is that of the merged CombatPathingGoalPolicyFlank_893e90.h; the merged CombatPathingGoalPolicyFlankDistant_8939c0.h lists
// one more float at 1C, which the constructor used here does not set.
class CombatPathingGoalPolicyFlankDistant
{
public:
    // The place to get to is found by the search.
    CombatPathingGoalPolicyFlankDistant(const NiPoint3& a_start, float a_distance) : unk00(a_start), unk0C(0.0f, 0.0f, 0.0f), unk18(a_distance) {}

    NiPoint3 unk00;  // 00
    NiPoint3 unk0C;  // 0C
    float    unk18;  // 18
};
static_assert(sizeof(CombatPathingGoalPolicyFlankDistant) == 0x1C, "CombatPathingGoalPolicyFlankDistant size");

// Turns a fighting actor towards what it aims at.
class CombatAimController : public CombatObject
{
public:
    CombatAimController(CombatController* a_controller, std::uint32_t a_priority);  // callee at 0x809ee0
    virtual void Unk05();     // 05
    virtual void Unk06();     // 06
    virtual void Unk07();     // 07
    virtual void Activate();  // 08

    static void* operator new(std::size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    ActorMagicCaster* magicCaster;       // 10
    NiPoint3          aimLocation;       // 18
    float             unk24;             // 24
    CombatController* combatController;  // 28
    ActorHandle       targetHandle;      // 30
    std::uint32_t     priority;          // 34
    std::uint32_t     ownerID;           // 38
    std::uint32_t     flags;             // 3C
    float             unk40;             // 40
    std::uint32_t     unk44;             // 44
};
static_assert(sizeof(CombatAimController) == 0x48, "CombatAimController size");

// An aim controller that keeps the actor from aiming on its own.
class CombatDisableAimController : public CombatAimController
{
public:
    // Sets two flags of the base.
    CombatDisableAimController(CombatController* a_controller, std::uint32_t a_priority) : CombatAimController(a_controller, a_priority)
    {
        flags |= kDisableFlags;
    }
    std::uint32_t GetObjectType() override;  // 02

    static constexpr std::uint32_t kDisableFlags = 0x11;
};

// The behavior that goes around the target at a distance.
class CombatBehaviorFlankDistant
{
public:
    void Enter();  // compared: 0x898ac0

    NiPointer<CombatPath>          path;           // 00
    NiPointer<CombatAimController> aimController;  // 08
};
static_assert(sizeof(CombatBehaviorFlankDistant) == 0x10, "CombatBehaviorFlankDistant size");
