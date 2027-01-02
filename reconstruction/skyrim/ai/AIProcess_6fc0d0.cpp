// Source exposure: mixed (the sibling momusdigital/f4_decomp@ac7151ed; names in merged units of this repository; the pinned image listing).
// Code origin: adapted from the sibling momusdigital/f4_decomp@ac7151ed; the adapted body is named below.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: AIProcess::InitLoadGame, after momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140e40000_2_f4.cpp:261 and src/f4staging/f4blk_140e40000_3_f4_mbsuntypedpointerhandle.cpp:405 (CC0-1.0).
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x6fc0d0 AIProcess::InitLoadGame
// CI hash: 0x6fc0d0 ?InitLoadGame@AIProcess@@QEAAXPEAVBGSLoadFormBuffer@@@Z
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140e40000_2_f4.cpp:261 (InitLoadGame)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140e40000_3_f4_mbsuntypedpointerhandle.cpp:405 (InitLoadGameFurniture)
// apLoadGameBuffer, pActor: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// RefPointer, spTarget, spOccupiedFurniture, kNoMarker: GUESS(low)
#include "AIProcess_6fc0d0.h"

namespace
{
    // Stands for no place to sit or lie on a piece of furniture.
    constexpr std::uint32_t kNoMarker = 0xFFFFFFFF;
}

// Brings a loaded process back to work: sets its level, goes on with its packages, and for an actor near the player takes the saved
// place on a piece of furniture again or gives it up, and goes on with the objects that wait to be equipped.
void AIProcess::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    using RefPointer = BSPointerHandleSmartPointer<HandleManager17ebe0<TESObjectREFR>>;

    if (pMiddleHigh) {
        ucProcessLevel = pHigh == nullptr;
    } else {
        ucProcessLevel = (pMiddleLow == nullptr) + 2;
    }

    CurrentPackage.Function6e0b40(apLoadGameBuffer);

    if (pMiddleHigh) {
        const AutoMemContext context(kMiddleHighProcessContext);
        Actor* const pActor = apLoadGameBuffer->GetActor();
        pMiddleHigh->RunOncePackage.Function6e0b40(apLoadGameBuffer);

        RefPointer spTarget(hTarget);
        RefPointer spOccupiedFurniture(pMiddleHigh->hOccupiedFurniture);
        if (spOccupiedFurniture) {
            if (spOccupiedFurniture->pObjectReference->cFormType != TESForm::kFurnitureType) {
                ClearFurniture(pActor);
            } else if (pActor && (pActor->IsDead(false) ||
                                  (!TESObjectREFR::ExistInSameSpace(pActor, spOccupiedFurniture.get(), true) && !spOccupiedFurniture->IsPerch()))) {
                ClearFurniture(pActor);
            } else if (pMiddleHigh->iCurrentFurnitureMarkerId != kNoMarker) {
                // NOTE: original does not look whether there is an actor here, nor in the branch without furniture below.
                if (pActor->GetSitSleepState() == SIT_SLEEP_NORMAL) {
                    spOccupiedFurniture->SetMarkerReserved(pMiddleHigh->iCurrentFurnitureMarkerId, pActor, true, false);
                } else {
                    spOccupiedFurniture->SetMarkerUsed(pMiddleHigh->iCurrentFurnitureMarkerId, pActor, true, true);
                }
            }
        } else if (pActor->IsInSittingSleepingState(false)) {
            pActor->actorState.SetSitSleepState(SIT_SLEEP_NORMAL);
            if (pActor == g_player3230778) {
                g_player3230778->sitHeadingDelta = 0.0f;
            }
        }

        if (pMiddleHigh->iReservedMarker >= 0 && spTarget) {
            spTarget->SetMarkerReserved(pMiddleHigh->iReservedMarker, pActor, true, false);
        }

        if (pActor) {
            Function729da0();
            Function7274c0(pActor);
            CheckCachedValueFlags(pActor);
            if (pActor->IsInKillMove()) {
                Function7286d0();
            }
        }

        MiddleHighUtil::InitLoadGame_QueuedItems(pMiddleHigh->pQueuedItems, apLoadGameBuffer);
    }
}
