// Source exposure: mixed (sibling sources; community declarations; merged units; the pinned image listing).
// Code origin: declarations.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: CombatUtilities::CalculateExactLOS from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1410b0000_1_f4.cpp (CC0-1.0); through the included headers, PickData6a2830::SetStartEnd from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_6_o2.cpp (CC0-1.0), PickData6a2830::SetTo, PickData6a2830::SetCollector and ShapeRayCastOutput6a2830::Reset from the merged skyrim_shared/actors/Actor_74b910.h, and the NiPoint3 constructors and operators from CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1410b0000_1_f4.cpp:210 CombatUtilities::CalculateExactLOS
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140020000_6_o2.cpp:304 bhkPickData::SetStartEnd
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1404c0000_8_o2.cpp:630 resembles TESForm::AsActor (found by the similarity check after the draft; nothing was adapted from it; CC0-1.0)
// CombatUtilities, CombatUtilities::CalculateExactLOS, apAttacker, apTarget, arAttackerLOSLocation, arTargetLOSLocation, aiCollisionLayer: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// clear, targetActor, hit, reference, collector, pickData: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); local names
// g_zeroPoint331c458, kLayerMask, GetLOSPoint, GetAttackerOffset, GetTargetOffset, a_ref, a_attacker, a_target, layer, filter, from, to, point: GUESS(low)
// Actor, TESObjectREFR, SpecificItemCollector, CollisionFilter6a2830, PickData6a2830: from skyrim_shared/actors/Actor_6a2830.h, labelled there
#pragma once

#include <cstdint>

#include "skyrim_shared/actors/Actor_6a2830.h"

extern const NiPoint3 g_zeroPoint331c458;  // data at 0x331c458

// Helpers for fights. Other merged headers declare the class with other functions; this one holds the sight test only.
class CombatUtilities
{
public:
    // Tells whether nothing stands between an attacker at one place and a target at another.
    static bool CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLOSLocation, const NiPoint3& arTargetLOSLocation,
        std::int32_t aiCollisionLayer);  // compared: 0x8689e0
};
