// Source exposure: mixed (sibling sources; community headers; CrashLogger PDB names; merged units; the pinned image listing).
// Code origin: adapted from the Fallout 4 decompilation cited below; offsets and constants checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x7c0c70 SpectatorPackage::Update
// CI hash: 0x7c0c70 ?Update@SpectatorPackage@@QEAAXPEAVActor@@@Z
// 0x7c23f0 SpectatorPackage::ComputeCenterPoint
// CI hash: 0x7c23f0 ?ComputeCenterPoint@SpectatorPackage@@QEAAXXZ
// Adapted bodies: SpectatorPackage::ComputeCenterPoint from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f50000_a_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f50000_a_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp:52
// Adapted bodies: SpectatorPackage::Update and BSTArray::RemoveFast (here the free function RemoveFast) from momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f50000_9_f4.cpp (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f50000_9_f4.cpp:330 SpectatorPackage::Update
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f50000_9_f4.cpp:297 BSTArray::RemoveFast
// SpectatorPackage::Update, SpectatorPackage::ComputeCenterPoint, RemoveFast: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// HasTopBoolBit: GUESS(low)
#include "SpectatorPackage_7c23f0.h"

// Tells whether the top bit of the actor's flags is set.
inline bool HasTopBoolBit(const Actor& a_actor)
{
    return (a_actor.boolBits >> 31) & 1;
}

// Takes elements out of an array; elements from its end move into the gap.
template <class T, class A>
inline void RemoveFast(BSTArray<T, A>& a_array, std::uint32_t a_index, std::uint32_t a_count)
{
    const std::uint32_t tail = a_array.iSize - a_index - a_count;
    const std::uint32_t moved = tail < a_count ? tail : a_count;
    a_array.DestructItems(a_index, a_count);
    a_array.MoveItems(a_array.QItems(), a_index, a_array.iSize - moved, moved, sizeof(T));
    a_array.iSize -= a_count;
}

// Adds the fight of the watching actor when a watched fighter has another target, and checks each pair of fighters: forgets a pair that was not noticed for long, forgets a target
// that is out of the fight, and brings the others up to date. Any change moves the middle of the fight.
void SpectatorPackage::Update(Actor* a_actor)
{
    bool      changed = false;
    const int size = static_cast<int>(threatInfoList.QSize());
    for (int i = 0; i < size; ++i) {
        const SpectatorThreatInfo& threat = threatInfoList[i];
        if (threat.source && threat.target) {
            const ActorRefPtr source(threat.GetSource());
            const ActorRefPtr target(threat.GetTarget());
            if (source) {
                const ActorRefPtr combatTarget(source->GetCurrentCombatTarget());
                if (combatTarget && combatTarget.get() != target.get()) {
                    AddThreatFromActorToCombatTarget(*a_actor);
                    changed = true;
                }
            }
        }
    }

    int count = static_cast<int>(threatInfoList.QSize());
    for (int i = 0; i < count; ++i) {
        BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator>& threats = threatInfoList;
        SpectatorThreatInfo&                                  threat = threats[i];
        const ActorRefPtr                                     source(threat.GetSource());
        const ActorRefPtr                                     target(threat.GetTarget());
        unsigned long                                         now = GetTickCount();
        if (now <= threat.lastPerceivedTime + kCheckInterval) {
            continue;
        }
        now = GetTickCount();
        const std::uint64_t lastPerceived = threat.lastPerceivedTime;
        if (static_cast<float>(now) >
            fAISpectatorRememberThreatTimer.data.f * kMillisecondsPerSecond + static_cast<float>(lastPerceived)) {
            RemoveFast(threats, i, 1);
            --count;
            --i;
            changed = true;
            continue;
        }
        if (target && (target->IsDead(false) || target->IsDeleted() || HasTopBoolBit(*target) || target->IsKnockedDown())) {
            threat.target = ActorHandle();
            changed = true;
            continue;
        }
        if (source) {
            if (a_actor->currentProcess && a_actor->GetDetectionCalculatedValue(source.get(), kDetectionPriority) <= 0) {
                continue;
            }
            const ActorRefPtr combatTarget(source->GetCurrentCombatTarget());
            if (target && combatTarget.get() != target.get()) {
                continue;
            }
        }
        changed = true;
        threat.Update();
    }

    if (changed) {
        ComputeCenterPoint();
    }
}

// Finds the middle and the size of the event from the known places of the fighters. Does nothing without pairs, and marks the
// package as completed when no pair has a known place.
void SpectatorPackage::ComputeCenterPoint()
{
    const int threatCount = static_cast<int>(threatInfoList.QSize());
    if (threatCount == 0) {
        return;
    }

    int placeCount = 0;
    NiPoint3 high = g_zeroPoint331c458;
    NiPoint3 low = g_zeroPoint331c458;

    // The box starts with the first pair that has a known place.
    int index;
    for (index = 0; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = threatInfoList[index];
        if (threat.hasSource) {
            if (!threat.hasTarget) {
                high = threat.sourcePosition;
                low = high;
                placeCount = 1;
                break;
            }
            high.x = Max(threat.sourcePosition.x, threat.targetPosition.x);
            high.y = Max(threat.sourcePosition.y, threat.targetPosition.y);
            high.z = Max(threat.sourcePosition.z, threat.targetPosition.z);
            low.x = Min(threat.sourcePosition.x, threat.targetPosition.x);
            low.y = Min(threat.sourcePosition.y, threat.targetPosition.y);
            low.z = Min(threat.sourcePosition.z, threat.targetPosition.z);
            placeCount = 2;
            break;
        }
        if (threat.hasTarget) {
            high = threat.targetPosition;
            low = high;
            placeCount = 1;
            break;
        }
    }

    // The later pairs widen the box by their places with the radius around them.
    for (++index; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = threatInfoList[index];
        if (threat.hasSource) {
            RaiseTo(high, NiPoint3(threat.radius + threat.sourcePosition.x, threat.radius + threat.sourcePosition.y, threat.radius + threat.sourcePosition.z));
            LowerTo(low, NiPoint3(threat.sourcePosition.x - threat.radius, threat.sourcePosition.y - threat.radius, threat.sourcePosition.z - threat.radius));
            ++placeCount;
        }
        if (threat.hasTarget) {
            RaiseTo(high, NiPoint3(threat.radius + threat.targetPosition.x, threat.radius + threat.targetPosition.y, threat.radius + threat.targetPosition.z));
            LowerTo(low, NiPoint3(threat.targetPosition.x - threat.radius, threat.targetPosition.y - threat.radius, threat.targetPosition.z - threat.radius));
            ++placeCount;
        }
    }

    if (placeCount == 0) {
        completed = true;
        return;
    }

    // The event reaches from the middle of the box to the farthest place, plus the radius of that place.
    const NiPoint3 center = (low + high) * 0.5f;
    float farthestSquared = 0.0f;
    float farthestRadius = 0.0f;
    for (index = 0; index < threatCount; ++index) {
        const SpectatorThreatInfo& threat = threatInfoList[index];
        if (threat.hasSource || threat.hasTarget) {
            if (threat.hasSource) {
                const float distanceSquared = (center - threat.sourcePosition).SqrLength();
                if (distanceSquared >= farthestSquared) {
                    farthestRadius = threat.radius;
                    farthestSquared = distanceSquared;
                }
            }
            if (threat.hasTarget) {
                const float distanceSquared = (center - threat.targetPosition).SqrLength();
                if (distanceSquared >= farthestSquared) {
                    farthestRadius = threat.radius;
                    farthestSquared = distanceSquared;
                }
            }
        }
    }
    eventCenter = center;
    eventRadius = std::sqrt(farthestSquared) + farthestRadius;
}
