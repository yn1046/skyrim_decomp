// Source exposure: mixed (community headers; CrashLogger PDB names; sibling sources, through the included header; the pinned image listing).
// Code origin: reconstructed from the pinned image listing; the list bodies in the header are adapted.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x72ef10 ActorProcess::CheckforNewPackage_MiddleHigh
// CI hash: 0x72ef10 ?CheckforNewPackage_MiddleHigh@ActorProcess@@QEAA_NPEAVActor@@_N@Z
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh-root-includes.json
// Adapted bodies: none in this file; BSSimpleList::~BSSimpleList, RemoveAll, RemoveHead, IsEmpty and Remove are in ActorProcess_72ef10.h, which names their sources
#include "ActorProcess_72ef10.h"

// An actor that stands, sits or sleeps looks for another package; when one is found, the objects it wanted are dropped and a
// sleeper's actor base is told.
bool ActorProcess::CheckforNewPackage_MiddleHigh(Actor* a_actor, bool a_force)
{
    if (a_actor->IsInDialogue() || a_actor->IsAlarmed() || a_actor->Function696a40()) {
        return false;
    }
    const SIT_SLEEP_STATE state = a_actor->GetSitSleepState();
    if (state != SIT_SLEEP_NORMAL && state != SIT_SLEEP_SITTING && state != SIT_SLEEP_SLEEPING) {
        return false;
    }

    const TESPackage* const runOncePackage = GetRunOncePackage();
    StopRunOncePackage(a_actor);
    if (runOncePackage) {
        SetupNewPackage();
    }

    const float             hour = g_calendar21a05d0->GetHour();
    const TESPackage* const package = a_actor->Function6a15c0();
    const ActorPackage*     current = GetCurrentActorPackage();
    const bool sleeps = package && (package->packType == TESPackage::kSleep ||
                                    (current && current->HasFlag21()));

    const bool found = CheckforNewPackage_Priv(a_actor, a_force);
    middleLow->hourPackageEvaluated = static_cast<std::int32_t>(hour);

    if (found) {
        middleHigh->unk308 = 2;
        Function6f71b0(false);
        SetCurrentActionComplete(false);
        SetPackageDone(false);
        SetTargetActivated(false);
        ClearObjectsToAcquire();

        if (sleeps) {
            TESNPC* const actorBase = a_actor->GetActorBase();
            const ActorPackage* const running = GetCurrentActorPackage();
            bool                      flag = true;
            if (running && running->HasFlag21()) {
                flag = false;
            }
            if (actorBase) {
                actorBase->Function3c4440(a_actor, true, flag, false, true);
            }
        }
        a_actor->Function6a2150();
    }
    return found;
}
