// Source exposure: mixed (a Fallout 4 sibling body; the other sources named in the header; the pinned image listing).
// Code origin: first reconstructed from the pinned image listing, then adapted in part from the sibling body cited below
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140f219a0.cpp:412
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x792650 ActorMover::BuildRequest
// CI hash: 0x792650 ?BuildRequest@ActorMover@@SAXPEAVActor@@AEBV?$BSTSmartPointer@VBSPathingRequest@@@@AEBVBSPathingLocation@@MPEAVBSPathingAvoidNodeArray@@@Z
// Adapted bodies: ActorMover::BuildRequest, from src/f4global/f4g_140f219a0.cpp:412 (the same function of a later game, CC0-1.0)
// kOpensDoors, kUnk3, kUnk4, kUnk5, kUnk6, kSearchFlag5, kFlyState5, parameters, rider, radius, attributes, handle, isFollower, lockData: GUESS(low)
#include "ActorMover_792650.h"

// What a request says about its actor. kUnkN is a bit whose meaning is not known.
constexpr std::uint32_t kOpensDoors = 1 << 2;
constexpr std::uint32_t kUnk3 = 1 << 3;
constexpr std::uint32_t kUnk4 = 1 << 4;
constexpr std::uint32_t kUnk5 = 1 << 5;
constexpr std::uint32_t kUnk6 = 1 << 6;
constexpr std::uint16_t kSearchFlag5 = 1 << 5;
// A state of flight whose meaning is not known.
constexpr std::uint32_t kFlyState5 = 5;

// Fills in a request for a path from where the actor stands to a place: where it ends, what it keeps away from and
// what the search has to know about the actor. Without a radius of its own the goal gets the default one, and without
// that the fallback, which is the largest float in the image.
void ActorMover::BuildRequest(Actor* a_actor, const BSTSmartPointer<BSPathingRequest>& a_request, const BSPathingLocation& a_destination, float a_goalRadius, BSPathingAvoidNodeArray* a_avoidNodes)
{
    a_request->start.location = g_pathing31df208->BuildFollowPath(a_actor);
    a_request->goal.SetLocation(a_destination);
    if (a_goalRadius <= 0.0f) {
        if (g_defaultGoalRadius1abd0f8 <= 0.0f) {
            a_request->goal.SetGoalRadius(g_defaultRadius17ed6a8);
        } else {
            a_request->goal.SetGoalRadius(g_defaultGoalRadius1abd0f8);
        }
    } else {
        a_request->goal.SetGoalRadius(a_goalRadius);
    }
    a_request->restrictions.avoidNodeArray = BSTSmartPointer<BSPathingAvoidNodeArray>(a_avoidNodes);

    BSTSmartPointer<MovementParameters> parameters(new MovementParameters(a_actor->GetStrideScale6860d0(false, false),
        a_actor->GetNormalizedAcceleration(), a_actor->GetNormalizedDeceleration(), a_actor->GetStrideScale6860d0(false, false),
        a_actor->GetNormalizedAngleAcceleration()));
    a_request->defaultParameters = BSTSmartPointer<IMovementParameters>(parameters.get());

    // The rider of a mount is nothing to keep clear of.
    if (a_actor->IsAMount()) {
        NiPointer<Actor> rider;
        if (a_actor->GetMountedBy(rider)) {
            a_request->SetActorAvoidanceParametersIgnoreOneActor(rider->formID);
        } else {
            a_request->ClearIndexList();
        }
    } else {
        a_request->ClearIndexList();
    }

    const float radius = (a_actor->GetFlyState() != 0 && a_actor->GetFlyState() != kFlyState5) ? a_actor->GetFlightRadius() :
                                                                                         a_actor->Function685970() * g_radiusScale1b5be14;
    BSPathingActorAttributes& attributes = a_request->actorAttributes;
    attributes.radius = radius;
    attributes.height = a_actor->GetHeight();

    // guess: a follower can open the locks that the player can open.
    ActorHandle handle = a_actor->GetHandle();
    const bool  isFollower = g_player3230778->IsActorFollowingPlayer(a_actor);
    if (isFollower) {
        handle = g_playerHandle3230774;
    }
    BSTSmartPointer<PathingLockData> lockData(new PathingLockData(handle, !isFollower));
    a_request->Function11cbe20(BSTSmartPointer<BSPathingLockData>(lockData.get()));

    a_request->actorAttributes.data = (a_request->actorAttributes.data & ~(kOpensDoors | kUnk3)) | (a_actor->GetRace()->CanOpenDoors() * kOpensDoors + kUnk3);
    a_request->actorAttributes.SetFlag(kUnk4, a_actor->Function673b20());
    a_request->actorAttributes.SetFlag(kUnk5, a_actor->Function674540());
    a_request->actorAttributes.SetFlag(kUnk6, a_actor->Function673b40());
    a_request->searchParameters.SetFlag(kSearchFlag5, a_actor->Function673b90());
}
