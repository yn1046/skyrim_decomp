// Source exposure: mixed (community headers; CrashLogger PDB names and layout; a name of a 2013 linker map (sibling symbol map); sibling sources momusdigital/fnv_decomp@2b07cb3e, momusdigital/f3_decomp@f5bac1b5 and momusdigital/f4_decomp@ac7151ed; merged units of this project; the pinned image listing).
// Code origin: reconstructed from the pinned image listing; the list bodies are adapted as named under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BSSimpleList::~BSSimpleList, RemoveAll, RemoveHead, IsEmpty and Remove, the template as in the merged skyrim/ai/ActorProcess_726820.h
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bscore/bssimplelist.inl:62
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bscore/bssimplelist.inl:81
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140390000_8_o2.cpp:557
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e605f0.cpp:162 (BSSimpleList::RemoveHead resembles it)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/bscore/bssimplelist.cpp:91 resembles BSSimpleList::~BSSimpleList (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bssystem/archive.cpp:5557 resembles BSSimpleList::~BSSimpleList (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e605f0.cpp:114 resembles BSSimpleList::~BSSimpleList (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e57110.cpp:855 resembles BSSimpleList::RemoveAll (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140e605f0.cpp:119 resembles BSSimpleList::Remove (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140e00000_f_o2.cpp:220 resembles Actor::GetSitSleepState (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Resembles CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTList.h:188, for BSSimpleList::~BSSimpleList (found by the origin check after drafting; not opened; nothing was adapted from it; MIT)
// BSSimpleList, BSSimpleList::item, BSSimpleList::next, node: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSSimpleList::RemoveAll, BSSimpleList::RemoveHead, BSSimpleList::IsEmpty: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// BSSimpleList::Remove: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// BSSimpleList::DestroyCallback, a_item, a_destroy, a_context, previous, after: GUESS(low)
// ActorProcess, ActorProcess::middleLow, ActorProcess::middleHigh, ActorProcess::high, ActorProcess::currentPackage, ActorPackage, ActorPackage::packageLock, ActorPackage::package, ActorPackage::modifiedPackageFlag, MiddleLowProcessData, MiddleLowProcessData::hourPackageEvaluated, MiddleHighProcessData, runOncePackage, objects: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN; only the members used here are declared
// ActorProcess::CheckforNewPackage_MiddleHigh, ActorProcess::CheckforNewPackage_Priv, ActorProcess::SetupNewPackage: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the sibling calls the class AIProcess
// ObjectstoAcquire: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// hRef, pObject, bSteal, bKill: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/ActorProcess_726820.h
// iAmount, ObjectRefHandle::handle: STANDIN GUESS(low); as in the merged skyrim/ai/ActorProcess_726820.h
// ObjectRefHandle, Actor::actorState1, GetSitSleepState: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GetActorBase: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); a member of Actor there
// ActorPackage::Clear: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/ActorProcess_6eac50.h
// ActorProcess::GetCurrentActorPackage: GUESS(low); as in the merged skyrim_shared/actors/Actor_696060.h
// TESForm, FormType, FormType::NPC, TESForm::formType: from skyrim_shared/forms/TESForm.h, labelled there
// Calendar, Calendar::GetHour, g_calendar21a05d0: from skyrim_shared/world/Calendar_785fe0.h, labelled there
// TESPackage, TESNPC, TESObjectREFR, Actor, TESBoundObject: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only the members used here
// Actor::IsAlarmed: CRASHLOGGER_PDB(59818@2026.10.24)
// Actor::IsInDialogue: GUESS(low); the name of the merged skyrim/ai/Actor.h, which credits CrashLogger; the committed name list has no name for 0x6a15e0
// Actor::Function696a40, Actor::Function6a15c0, Actor::Function6a2150, TESNPC::Function3c4440, ActorProcess::Function6f71b0: GUESS(low); named by address
// ActorProcess::SetCurrentActionComplete, ActorProcess::SetPackageDone, ActorProcess::SetTargetActivated: GUESS(low); the names merged units give them
// SIT_SLEEP_STATE: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/AIProcess_709000.h
// SIT_SLEEP_NORMAL: GUESS(low); as in the same header
// TESPackage::packFlags, TESPackage::packType, TESObjectREFR::baseObject: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SIT_SLEEP_SITTING, SIT_SLEEP_SLEEPING, TESPackage::kSleep: GUESS(low)
// GetRunOncePackage: SYMBOLS(tesv-2013-map); as in the merged skyrim/ai/Actor.h
// HasFlag21, StopRunOncePackage, ClearObjectsToAcquire, a_actor, a_force, a_value, a_complete, a_done, a_activated, a_arg3, a_arg4, a_arg5, a_arg6, unk<offset>: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "skyrim_shared/forms/TESForm.h"
#include "skyrim_shared/world/Calendar_785fe0.h"

class Actor;

// A list whose first element lies in the list itself.
template <class T>
class BSSimpleList
{
public:
    using DestroyCallback = void (*)(BSSimpleList*, void*);

    ~BSSimpleList() { RemoveAll(nullptr, nullptr); }

    // An empty list is a head without an item and without a next link.
    bool IsEmpty() const { return !next && !item; }

    // Drops every element; the other nodes go to the callback, or are deleted when there is none.
    void RemoveAll(DestroyCallback a_destroy, void* a_context)  // out-of-line copy: 0x17f6b0
    {
        while (next) {
            BSSimpleList* const after = next->next;
            next->next = nullptr;
            if (a_destroy) {
                a_destroy(next, a_context);
            } else {
                delete next;
            }
            next = after;
        }
        item = T();
    }

    // Drops the first element; the second one takes its place.
    void RemoveHead(DestroyCallback a_destroy, void* a_context)
    {
        BSSimpleList* const node = next;
        if (node) {
            next = node->next;
            item = node->item;
            node->next = nullptr;
            if (a_destroy) {
                a_destroy(node, a_context);
            } else {
                delete node;
            }
        } else {
            item = T();
        }
    }

    // Drops the first element that equals a_item.
    void Remove(const T& a_item, DestroyCallback a_destroy, void* a_context)
    {
        if (!a_item || IsEmpty()) {
            return;
        }
        BSSimpleList* node = this;
        BSSimpleList* previous = this;
        while (node && node->item != a_item) {
            previous = node;
            node = node->next;
        }
        if (node) {
            if (node == this) {
                RemoveHead(a_destroy, a_context);
            } else {
                previous->next = node->next;
                node->next = nullptr;
                if (a_destroy) {
                    a_destroy(node, a_context);
                } else {
                    delete node;
                }
            }
        }
    }

    T             item;  // 00
    BSSimpleList* next;  // 08
};
static_assert(sizeof(BSSimpleList<void*>) == 0x10, "BSSimpleList size");

// A package of behaviour; only its type is used here.
class TESPackage : public TESForm
{
public:
    static constexpr std::uint8_t kSleep = 4;

    std::uint32_t packFlags;  // 20
    std::uint8_t  packType;   // 24
};

class TESNPC : public TESForm
{
public:
    void Function3c4440(Actor* a_actor, bool a_arg3, bool a_arg4, bool a_arg5, bool a_arg6);  // callee at 0x3c4440
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_SITTING = 3,
    SIT_SLEEP_SLEEPING = 7
};

class TESObjectREFR : public TESForm
{
public:
    // The base object, when it is an actor base.
    TESNPC* GetActorBase() const
    {
        return baseObject && baseObject->formType == FormType::NPC ? static_cast<TESNPC*>(baseObject) : nullptr;
    }

    std::uint8_t unk20[0x20];  // 20
    TESForm*     baseObject;   // 40
};
static_assert(offsetof(TESObjectREFR, baseObject) == 0x40, "TESObjectREFR::baseObject offset");

class Actor : public TESObjectREFR
{
public:
    bool        IsInDialogue();   // callee at 0x6a15e0
    bool        IsAlarmed();      // callee at 0x681d60
    bool        Function696a40();  // callee at 0x696a40
    TESPackage* Function6a15c0();  // callee at 0x6a15c0
    void        Function6a2150();  // callee at 0x6a2150

    // Whether the actor stands, sits or sleeps, or is on the way there.
    SIT_SLEEP_STATE GetSitSleepState() const { return static_cast<SIT_SLEEP_STATE>((actorState1 >> 14) & 0xF); }

    std::uint8_t  unk48[0x80];  // 48
    std::uint32_t actorState1;  // C8
};
static_assert(offsetof(Actor, actorState1) == 0xC8, "Actor::actorState1 offset");

struct ActorPackage
{
    void Clear(Actor& a_actor);  // callee at 0x6e0210

    std::uint64_t packageLock;          // 00
    TESPackage*   package;              // 08
    std::uint8_t  unk10[0x14];          // 10
    std::uint32_t modifiedPackageFlag;  // 24
    std::uint64_t unk28;                // 28

    // Bit 21 of the modified package flags.
    bool HasFlag21() const { return ((modifiedPackageFlag >> 21) & 1) != 0; }
};
static_assert(sizeof(ActorPackage) == 0x30, "ActorPackage size");

class TESBoundObject;

// A number that stands for a reference; zero stands for none.
struct ObjectRefHandle
{
    // Non-trivial in the game's handle class; releases no resource here.
    ~ObjectRefHandle() {}

    std::uint32_t handle;  // 00
};
static_assert(sizeof(ObjectRefHandle) == 0x4, "ObjectRefHandle size");

// Something that an actor wants to have.
struct ObjectstoAcquire
{
    ObjectRefHandle hRef;       // 00
    TESBoundObject* pObject;    // 08
    std::int32_t    iAmount;    // 10
    std::uint32_t   unk14[4];   // 14
    bool            bSteal;     // 24
    bool            bKill;      // 25
};
static_assert(sizeof(ObjectstoAcquire) == 0x28, "ObjectstoAcquire size");

struct MiddleLowProcessData
{
    std::int32_t hourPackageEvaluated;  // 0
};

struct MiddleHighProcessData
{
    std::uint8_t  unk00[0x58];     // 00
    ActorPackage  runOncePackage;  // 58
    std::uint8_t  unk88[0x280];    // 88
    std::uint16_t unk308;          // 308
};
static_assert(offsetof(MiddleHighProcessData, runOncePackage) == 0x58, "runOncePackage offset");
static_assert(offsetof(MiddleHighProcessData, unk308) == 0x308, "unk308 offset");

class ActorProcess
{
public:
    // Looks for another package for an actor that is processed at the middle high level.
    bool CheckforNewPackage_MiddleHigh(Actor* a_actor, bool a_force);  // compared: 0x72ef10

    bool CheckforNewPackage_Priv(Actor* a_actor, bool a_force);  // callee at 0x6ece20
    void SetupNewPackage();                                      // callee at 0x6f3ef0
    void Function6f71b0(bool a_value);                           // callee at 0x6f71b0
    void SetCurrentActionComplete(bool a_complete);              // callee at 0x6e96b0
    void SetPackageDone(bool a_done);                            // callee at 0x6eb840
    void SetTargetActivated(bool a_activated);                   // callee at 0x6ea920

    // Stops the run once package, when there is one.
    void StopRunOncePackage(Actor* a_actor)
    {
        if (GetRunOncePackage()) {
            middleHigh->runOncePackage.Clear(*a_actor);
        }
    }

    // The run once package of the middle high data, when there is any.
    TESPackage* GetRunOncePackage() const { return middleHigh ? middleHigh->runOncePackage.package : nullptr; }

    // The record of the current package, when it holds a package; the run once package is not asked.
    const ActorPackage* GetCurrentActorPackage() const { return currentPackage.package ? &currentPackage : nullptr; }

    // Deletes the objects the actor wanted to get.
    void ClearObjectsToAcquire()
    {
        while (!objects.IsEmpty()) {
            ObjectstoAcquire* const object = objects.item;
            delete object;
            objects.Remove(object, nullptr, nullptr);
        }
    }

    MiddleLowProcessData*           middleLow;       // 00
    MiddleHighProcessData*          middleHigh;      // 08
    void*                           high;            // 10
    ActorPackage                    currentPackage;  // 18
    std::uint8_t                    unk48[0x18];     // 48
    BSSimpleList<ObjectstoAcquire*> objects;         // 60
};
static_assert(offsetof(ActorProcess, currentPackage) == 0x18, "currentPackage offset");
static_assert(offsetof(ActorProcess, objects) == 0x60, "objects offset");
