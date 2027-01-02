// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; merged units of this project).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x6797c0 Actor::DamageHealth
// Adapted bodies: none
#include "Actor_6797c0.h"

// Takes health from the actor, scaled by the difficulty, and says whether the actor is dead afterwards.
bool Actor::DamageHealth(float a_damage, Actor* a_attacker, bool a_unk3)
{
    if (IsInvulnerable() || TestBit(boolFlags, kIsInKillMoveBit)) {
        return false;
    }

    if (actorState1.lifeState == ACTOR_LIFE_STATE::kEssentialDown && Function674030(a_attacker)) {
        actorState1.lifeState = ACTOR_LIFE_STATE::kAlive;
    }

    float       change = -a_damage;
    // guess: the last argument says whether the player takes the damage; the name it has in the included declaration may be the wrong way round
    const float multiplier = Function421cc0(g_player3230778->difficulty, static_cast<std::int32_t>(ActorValue::kHealth), this == g_actor31df300);
    // NOTE: original turns the flag into a number and tests that number with a tolerance
    if (IsNearZero(a_unk3) || multiplier < 1.0f) {
        change *= multiplier;
    }

    const float damage = -change;
    if (damage > 0.0f) {
        if (combatController) {
            combatController->Function560f50(a_attacker, damage);
        }
        if (this != g_actor31df300 && currentProcess && !GetEssential(false) && Function674030(a_attacker)) {
            currentProcess->AddTrackedDamage(a_attacker, damage);
        }
        ModActorValue(ACTOR_VALUE_MODIFIER::kDamage, ActorValue::kHealth, -damage, a_attacker);
        if (IsTaskPoolRequired()) {
            g_taskQueue3242650->Function6675a0(kQueueDamageObject, this, a_damage);
        } else {
            TESObjectREFR::DamageObject(a_damage, false);
        }
    }
    return IsDead(false);
}
