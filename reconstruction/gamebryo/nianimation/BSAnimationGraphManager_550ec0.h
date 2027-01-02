// Source exposure: mixed (community headers; the public Fallout 4 sibling decompilation; the pinned image listing; through the included headers, CrashLogger PDB names, sibling symbol-file names and the executable's run-time type information).
// Code origin: adapted from the cited sibling bodies and checked against the pinned image listing; names as labelled below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: BSAnimationGraphManager::ForEachAnimationGraph and AnimationSystemUtils::VisithkbGraphFunctor::operator() from the first sibling file below (CC0-1.0). Changes: the context number, and the functor always stops the walk.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140ec0000_e_f4.cpp:545 (the loop), :470 (the functor)
// BSAnimationGraphManager, boundChannels, bumpedChannels, graphs, subManagers, updateLock, BSAnimationGraphChannel: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial view
// ForEachAnimationGraph, arFunctor, eResult, AnimationSystemUtils::VisithkbGraphFunctor, rFunctor, aspGraph, arGraph: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// SyncAnimEventsPtr550ec0, IsSyncAnimEventFunctor550ec0, events, name, found, a_name, a_events, stored, Contains, kMemoryContext3A, unk70: GUESS(low)
// AutoMemContext, BSContainer, BSFixedStringCS, BShkbAnimationGraph, BSIntrusiveRefCounted, BSSpinLock, BSSpinLockGuard, BSTArray, BSTEventSink, BSTSet_550ec0, BSTSmallArray, BSTSmartPointer, ForEachResult, kContinue, kStop, Obj17b0700, ProjectDBData: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/AutoMemContext.h"
#include "bscore/BSFixedStringCS_14dd760.h"
#include "bscore/BSIntrusiveRefCounted.h"
#include "bscore/BSSpinLockGuard_199fa0.h"
#include "bscore/BSTSmallArray_7dd8c0.h"
#include "bscore/BSTSmartPointer_194880.h"
#include "gamebryo/nianimation/BShkbAnimationGraph_7dd8c0.h"
#include "unmapped/support/Obj17b0700.h"

class BSAnimationGraphChannel;

// guess: a pointer to the events of a behavior project that keep animations in step; null without project data. The bytes
// test it once more after the choice, which a plain pointer that is tested in the functor does not give.
class SyncAnimEventsPtr550ec0
{
public:
    explicit SyncAnimEventsPtr550ec0(const BSTSet_550ec0<BSFixedStringCS>* a_events) : events(a_events) {}

    explicit operator bool() const { return events != nullptr; }

    // Whether the project keeps an event of this name in step. The set always hands the stored name out with the answer.
    bool Contains(const BSFixedStringCS& a_name) const
    {
        BSFixedStringCS stored;
        return events->Find(a_name, stored);
    }

    const BSTSet_550ec0<BSFixedStringCS>* events;  // 00
};

// Asks the project of a graph whether an event keeps animations in step.
struct IsSyncAnimEventFunctor550ec0
{
    void operator()(const BShkbAnimationGraph& arGraph)
    {
        const SyncAnimEventsPtr550ec0 events(arGraph.projectDBData ? &arGraph.projectDBData->SyncAnimEvents : nullptr);
        found = events ? events.Contains(*name) : false;
    }

    const BSFixedStringCS* name;   // 00
    bool                   found;  // 08
};
static_assert(offsetof(IsSyncAnimEventFunctor550ec0, found) == 0x08, "IsSyncAnimEventFunctor550ec0::found offset");

namespace AnimationSystemUtils
{
    // Calls the wrapped functor for the first graph that carries the expected name, then stops.
    template <class Functor>
    struct VisithkbGraphFunctor
    {
        BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& aspGraph)
        {
            BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
            if (aspGraph && aspGraph->GetSharedNamebd2ff0().value == Obj17b0700::g_unk326fb50.value) {
                rFunctor(*aspGraph);
                eResult = BSContainer::ForEachResult::kStop;
            }
            return eResult;
        }

        Functor& rFunctor;  // 00
    };
}

// The animation graphs of one object. Partial view.
class BSAnimationGraphManager :
    public BSTEventSink<BSAnimationGraphEvent>,  // 00
    public BSIntrusiveRefCounted                 // 08
{
public:
    // The allocation context for work on the graphs.
    static constexpr std::uint32_t kMemoryContext3A = 0x3A;

    // Hands each graph to the functor until it asks to stop.
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor)
    {
        AutoMemContext             context(kMemoryContext3A);
        BSSpinLockGuard            lock(updateLock);
        BSContainer::ForEachResult eResult = BSContainer::ForEachResult::kContinue;
        for (std::uint32_t i = 0; i < graphs.QSize() && eResult == BSContainer::ForEachResult::kContinue; ++i) {
            eResult = arFunctor(graphs[i]);
        }
    }

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>  boundChannels;   // 10
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>  bumpedChannels;  // 28
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>> graphs;          // 40
    BSTArray<BSTSmartPointer<BSAnimationGraphManager>>  subManagers;     // 58
    std::uint64_t                                       unk70[6];        // 70; the variable cache
    BSSpinLock                                          updateLock;      // A0
};
static_assert(offsetof(BSAnimationGraphManager, graphs) == 0x40, "BSAnimationGraphManager::graphs offset");
static_assert(offsetof(BSAnimationGraphManager, updateLock) == 0xA0, "BSAnimationGraphManager::updateLock offset");
