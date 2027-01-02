// Source exposure: mixed (community headers; merged units; CrashLogger PDB names; the executable's run-time type information; the Fallout 4 sibling decompilation, only through the included header; the pinned image listing).
// Code origin: original reconstruction, checked against the pinned image; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Actor: EXE_RTTI
// Actor::PostChangeAnimationManager: CRASHLOGGER_PDB(59818@2026.10.24)
// RemoveAnimEventSinksVisitor, actor, a_actor, a_graph, visitor, g_actorAnimationEventSink: GUESS(low)
#pragma once

#include "Actor_6b1ab0.h"

// The actor mediator, which hears the animation events of every actor; here only as the listener that it is.
// bsscript/Actor_6b6cb0.h declares it with its class ActorMediator, but that header's view of Actor clashes with the one used here.
extern BSTEventSink<BSAnimationGraphEvent>* g_actorAnimationEventSink;  // data at 0x3230a38

// Removes the listeners that an actor has added to an animation graph.
struct RemoveAnimEventSinksVisitor
{
    // Remembers whose listeners to remove.
    explicit RemoveAnimEventSinksVisitor(Actor* a_actor) : actor(a_actor) {}

    // Takes the actor and the shared listener off the lists of the graph.
    void operator()(const BSTSmartPointer<BShkbAnimationGraph>& a_graph)
    {
        if (a_graph) {
            a_graph->BSTEventSource<BSTransformDeltaEvent>::RemoveEventSink(actor);
            a_graph->BSTEventSource<BSAnimationGraphEvent>::RemoveEventSink(g_actorAnimationEventSink);
        }
    }

    Actor* actor;  // 00
};
