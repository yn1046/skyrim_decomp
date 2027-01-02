// Source exposure: mixed (the public Fallout 4 decompilation f4_decomp; community headers; merged headers of this repository, one of which cites CrashLogger PDB names; the pinned image listing).
// Code origin: KnockAreaEffect follows the cited sibling function; ApplyActorKnockEffect is original, from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x643490 BGSImpactManager::KnockAreaEffect
// Adapted bodies: KnockAreaEffect, from the cited sibling file (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140d10000_a_f4_mbstarray-nipoint3copy.cpp:125
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140d10000_b_f2.cpp:85 resembles ApplyActorKnockEffect (not opened while drafting; nothing was adapted from it; CC0-1.0)
// kMinMagnitude, sourceLocation, radiusSquared, player, actor, location, distance, distanceSquared, magnitude, i: GUESS(low)
#include "BGSImpactManager_643490.h"

#include <cmath>

// A stagger that is weaker than this is left out.
constexpr float kMinMagnitude = 0.0001f;

// Makes one actor stagger when it stands inside the radius; the strength falls with the square of the distance. The sibling
// calls this step a knock; the merged skyrim_shared/actors/Actor_69fc00.cpp shows that the called function starts a stagger.
inline void BGSImpactManager::ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSquared)
{
    const NiPoint3& location = apActor->data.location;
    // RULE-EXCEPTION: R16, the bytes give the three differences in the order of a plain list; the operator of the point class takes a copy first.
    const NiPoint3 distance(location.x - arSourceLocation.x, location.y - arSourceLocation.y, location.z - arSourceLocation.z);
    const float distanceSquared = distance.SqrLength();
    if (distanceSquared > afRadiusSquared) {
        return;
    }
    const float magnitude = (afRadiusSquared - distanceSquared) / afRadiusSquared * afMagnitude;
    if (std::abs(magnitude) > kMinMagnitude) {
        apActor->Function69fc00(magnitude, nullptr);
    }
}

// Makes the actors around an object stagger. The object itself is left out, also when it is the player.
void BGSImpactManager::KnockAreaEffect(TESObjectREFR* apRefObject, float afMagnitude, float afRadius)
{
    const NiPoint3 sourceLocation = apRefObject->data.location;
    const float radiusSquared = afRadius * afRadius;
    for (std::uint32_t i = 0; i < g_processLists219e570->highActorHandles.size(); ++i) {
        ActorRefPtr actor(g_processLists219e570->highActorHandles[i]);
        if (actor && actor.get() != apRefObject) {
            ApplyActorKnockEffect(actor.get(), sourceLocation, afMagnitude, radiusSquared);
        }
    }
    // the player is handled apart, so the list presumably leaves the player out
    PlayerCharacter* player = g_player3230778;
    if (player && apRefObject != player) {
        ApplyActorKnockEffect(player, sourceLocation, afMagnitude, radiusSquared);
    }
}
