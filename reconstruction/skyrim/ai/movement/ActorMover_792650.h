// Source exposure: mixed (community headers, CrashLogger PDB names, sibling sources and a sibling symbol map through the included header; a Fallout 4 sibling body; the pinned image listing).
// Code origin: declarations; BuildRequest is adapted in part, as the .cpp says; otherwise from the pinned image listing, corrected after the cited sibling body was read; names as labelled below
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// The adapted body of ActorMover::BuildRequest: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140f219a0.cpp:412
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1411daf60.cpp:234 resembles MovementParameters::operator new (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// ActorMover: CRASHLOGGER_PDB(59818@2026.10.24); as in the merged skyrim/ai/movement/ActorMover_78fd60.h
// ActorMover::BuildRequest: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/ai/movement/ActorMover_78fd60.h
// MovementParameters, MovementParameters::MovementParameters, PlayerCharacter::IsActorFollowingPlayer: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// PlayerCharacter: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// MovementParameters::maxSpeed: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the name of a member of another class there
// acceleration, deceleration, maxRotationSpeed, angleAcceleration: GUESS(low); as in the merged skyrim/ai/combat/CombatPath_8d9950.h
// g_defaultGoalRadius1abd0f8, g_player3230778, g_playerHandle3230774: GUESS(low)
// a_maxSpeed, a_acceleration, a_deceleration, a_maxRotationSpeed, a_angleAcceleration, a_size, a_actor, a_request, a_destination, a_goalRadius, a_avoidNodes: GUESS(low)
// Actor, ActorHandle, BSPathingRequest, BSPathingLocation, BSPathingAvoidNodeArray, BSTSmartPointer, IMovementParameters, PathingLockData: from skyrim/ai/combat/CombatPath_8da190.h and the headers it includes, labelled there
#pragma once

#include <cstddef>

#include "../combat/CombatPath_8da190.h"

// Movement parameters that keep the five values they are made with.
class MovementParameters : public IMovementParameters
{
public:
    MovementParameters(float a_maxSpeed, float a_acceleration, float a_deceleration, float a_maxRotationSpeed, float a_angleAcceleration) :
        maxSpeed(a_maxSpeed), acceleration(a_acceleration), deceleration(a_deceleration), maxRotationSpeed(a_maxRotationSpeed), angleAcceleration(a_angleAcceleration)
    {
    }
    ~MovementParameters() override;  // 00

    // Allocates from the game heap.
    static void* operator new(std::size_t a_size) { return MemoryManager::Instance().Allocate(a_size, 0, false); }

    float maxSpeed;           // 10
    float acceleration;       // 14
    float deceleration;       // 18
    float maxRotationSpeed;   // 1C
    float angleAcceleration;  // 20
};
static_assert(sizeof(MovementParameters) == 0x28, "MovementParameters size");

class PlayerCharacter : public Actor
{
public:
    bool IsActorFollowingPlayer(Actor* a_actor);  // callee at 0x749de0
};

extern const float       g_defaultGoalRadius1abd0f8;  // data at 0x1abd0f8
extern PlayerCharacter*  g_player3230778;             // data at 0x3230778
extern const ActorHandle g_playerHandle3230774;       // data at 0x3230774

// Sends an actor's wishes to the movement system. Partial view.
class ActorMover
{
public:
    // Fills in the common parts of a request.
    static void BuildRequest(Actor* a_actor, const BSTSmartPointer<BSPathingRequest>& a_request, const BSPathingLocation& a_destination, float a_goalRadius, BSPathingAvoidNodeArray* a_avoidNodes);  // compared: 0x792650
};
