// Source exposure: mixed (sibling sources; community declarations; merged units; the pinned image listing).
// Code origin: adapted from the Fallout 4 decompilation cited below; the offsets of the two points, the callees and the constants from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x8689e0 CombatUtilities::CalculateExactLOS
// CI hash: 0x8689e0 ?CalculateExactLOS@CombatUtilities@@SA_NPEAVActor@@PEAVTESObjectREFR@@AEBUNiPoint3@@2H@Z
// Adapted bodies: CombatUtilities::CalculateExactLOS from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1410b0000_1_f4.cpp (CC0-1.0); through the included headers, PickData6a2830::SetStartEnd from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_6_o2.cpp (CC0-1.0), PickData6a2830::SetTo, PickData6a2830::SetCollector and ShapeRayCastOutput6a2830::Reset from the merged skyrim_shared/actors/Actor_74b910.h, and the NiPoint3 constructors and operators from CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1410b0000_1_f4.cpp:210 CombatUtilities::CalculateExactLOS
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_6_o2.cpp:304 bhkPickData::SetStartEnd
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_8_o2.cpp:630 resembles TESForm::AsActor (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// CombatUtilities::CalculateExactLOS: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
#include "CombatUtilities_8689e0.h"

// The bits of a collision filter that hold the layer.
constexpr std::uint32_t kLayerMask = 0x7F;

// Only a form of the actor type becomes an actor.
inline Actor* TESForm::AsActor()
{
    return formType == FormType::ActorCharacter ? static_cast<Actor*>(this) : nullptr;
}

// The point of an object that is looked at: the head of an actor, else the middle of the bounds.
inline NiPoint3 GetLOSPoint(TESObjectREFR& a_ref)
{
    NiPoint3 point;
    if (Actor* const actor = a_ref.AsActor()) {
        point = actor->CalculateLOSLocation(kHead);
    } else {
        point = (a_ref.GetBoundMax() + a_ref.GetBoundMin()) * 0.5f + a_ref.data.location;
    }
    return point;
}

// How far the head of the attacker is from the place of the attacker.
inline NiPoint3 GetAttackerOffset(Actor* a_attacker)
{
    if (a_attacker) {
        return a_attacker->CalculateLOSLocation(kHead) - a_attacker->data.location;
    }
    return g_zeroPoint331c458;
}

// How far the point that is looked at is from the place of the target.
inline NiPoint3 GetTargetOffset(TESObjectREFR* a_target)
{
    if (a_target) {
        return GetLOSPoint(*a_target) - a_target->data.location;
    }
    return g_zeroPoint331c458;
}

// Casts a ray from the head of the attacker to the target, as if they stood at the given places. The line is clear when
// the ray hits nothing or the target itself. Layer -1 stands for the line-of-sight layer.
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLOSLocation,
    const NiPoint3& arTargetLOSLocation, std::int32_t aiCollisionLayer)
{
    bool               clear = false;
    const std::int32_t layer = aiCollisionLayer == -1 ? kLOS : aiCollisionLayer;
    const NiPoint3     from = GetAttackerOffset(apAttacker) + arAttackerLOSLocation;
    const NiPoint3     to = GetTargetOffset(apTarget) + arTargetLOSLocation;

    Actor* const          targetActor = apTarget ? apTarget->AsActor() : nullptr;
    CollisionFilter6a2830 filter = apAttacker ? apAttacker->GetCollisionFilterInfo() :
                                                (targetActor ? targetActor->GetCollisionFilterInfo() : CollisionFilter6a2830{ 0 });

    SpecificItemCollector collector(layer, filter);
    PickData6a2830        pickData;
    pickData.SetCollector(&collector);
    filter.filter = (filter.filter & ~kLayerMask) | (layer & kLayerMask);
    pickData.rayInput.filterInfo = filter.filter;
    pickData.SetStartEnd(from, to);

    NiAVObject* const hit = g_tes32303b8->Pick(pickData);
    if (!hit) {
        clear = true;
    } else {
        const TESObjectREFR* const reference = TESObjectREFR::FindReferenceFor3D(hit);
        if (apTarget && reference == apTarget) {
            clear = true;
        }
    }
    return clear;
}
