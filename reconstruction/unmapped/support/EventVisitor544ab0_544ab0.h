// Source exposure: mixed (the pinned image listing; community declarations; through the included headers, sibling sources and sibling symbol maps named there).
// Code origin: original reconstruction from the pinned image listing, with the containers of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: ReserveIds544ab0 has the steps of Reserve, and AppendIds544ab0 those of AppendTo, in the merged bscore/BSTArray_11c15f0.h
// BShkbAnimationGraph, BShkbAnimationGraph::projectName: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); declared again because Actor_6b0340.h, BShkbAnimationGraph_bc9aa0.h and BShkbAnimationGraph_bc9cf0.h, which have the project name, bring other array templates
// EventVisitor544ab0, EventVisitor544ab0::Function544ab0, projects, variables, files, eventName, foundAll, AnimationSet544050, AnimationSets544050, AnimationSets544050::Function544050, ProjectSets544ab0, FindSet, Context544050, Variables544050, graph: GUESS(low)
// FileIds544ab0, ReserveIds544ab0, AppendIds544ab0, g_defaultFiles32045d8, unk<offset>: GUESS(low)
// Source544ec0, outerIds, innerLists, Function544ec0: GUESS(low); the merged unmapped/support/FreeFunction_544ec0.h compares the function with an entry type of its own, which is not copied member by member; outerIds and innerLists are the members of its Source_544ec0, with the array class included here
// EmptyString17eed0: GUESS(low); as in the merged unmapped/support/TESModel_1eaaf0.h
// operator==, HashKeyce25f0, a_left, a_right, a_out, a_key, a_self, a_event, a_first, a_context, a_project, a_map, a_variables, a_graph, a_count, a_wanted, a_files, entry, sets, context, index, wanted, reserved, file, found, project, count, set: GUESS(low)
// BSFixedString, BSTHashMap, BSTArray, BSTArrayBase, BSScrapArrayAllocator, BSTArrayHeapAllocator, BSTSmartPointer, BSResource::ID, ForEachResult: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSFixedString.h"
#include "bscore/BSTArray_ce0a20.h"
#include "bscore/BSTHashMap_3dad50.h"
#include "bscore/BSTSmartPointer_122f8f0.h"
#include "bscore/ForEachResult.h"
#include "bssystem/ID_bea4f0.h"

// Pooled strings are equal when they share their characters.
inline bool operator==(const BSFixedString& a_left, const BSFixedString& a_right) { return a_left.value == a_right.value; }

// The hash of a pooled string is that of its address.
inline void HashKeyce25f0(std::uint32_t& a_out, const BSFixedString& a_key) { HashKeyce25f0(a_out, static_cast<const void*>(a_key.value)); }

// The shared string without characters.
const BSFixedString& EmptyString17eed0();  // callee at 0x17eed0

// The animation graph of an actor. Partial view up to the name of its project.
class BShkbAnimationGraph
{
public:
    std::uint8_t  unk000[0x1F0];  // 000
    BSFixedString projectName;    // 1F0
};
static_assert(offsetof(BShkbAnimationGraph, projectName) == 0x1F0, "BShkbAnimationGraph::projectName offset");

// The values that the conditions of an animation set are tested with.
class Variables544050;

// Where the conditions of an animation set find their values; the graph is asked for the names that the list lacks.
struct Context544050
{
    BShkbAnimationGraph*   graph;      // 00
    const Variables544050* variables;  // 08
};

// The names of some resource files.
using FileIds544ab0 = BSTArray<BSResource::ID, BSScrapArrayAllocator>;

// The animation files of one animation set. Nothing in it is read here.
struct Source544ec0
{
    BSTArray<std::uint32_t, BSTSmallArrayHeapAllocator<2 * sizeof(std::uint32_t)>> outerIds;  // 00
    BSTArray<BSTArray<std::uint32_t, BSTArrayHeapAllocator>,
        BSTSmallArrayHeapAllocator<sizeof(BSTArray<std::uint32_t, BSTArrayHeapAllocator>)>> innerLists;  // 18
};
static_assert(offsetof(Source544ec0, innerLists) == 0x18, "Source544ec0::innerLists offset");
static_assert(sizeof(Source544ec0) == 0x40, "Source544ec0 size");

// Appends the names of the files; tells whether the set has any.
bool Function544ec0(const Source544ec0* a_self, FileIds544ab0* a_out);  // callee at 0x544ec0

// The animation files that go together for some events, under some conditions. Partial view.
struct AnimationSet544050
{
    std::uint8_t  unk00[0x30];  // 00
    Source544ec0  files;        // 30
    std::uint8_t  unk70[0x18];  // 70
};
static_assert(offsetof(AnimationSet544050, files) == 0x30, "AnimationSet544050::files offset");
static_assert(sizeof(AnimationSet544050) == 0x88, "AnimationSet544050 size");

// The animation sets of one project.
class AnimationSets544050 : public BSTArray<AnimationSet544050, BSTArrayHeapAllocator>
{
public:
    // The index of the first set from a_first on that fits the event and the context, or kNoIndex.
    std::uint32_t Function544050(const BSFixedString& a_event, std::uint32_t a_first, const Context544050& a_context) const;  // callee at 0x544050
};

// The animation sets of all projects, by the name of the project.
using ProjectSets544ab0 = BSTHashMap<BSFixedString, AnimationSets544050*>;

// The animation set of a project that fits the event, or null. a_count gets the number of sets when the project has a list of them.
inline const AnimationSet544050* FindSet(const BSFixedString& a_project, const BSFixedString& a_event, const ProjectSets544ab0& a_map,
    const Variables544050* a_variables, BShkbAnimationGraph* a_graph, std::uint32_t& a_count)
{
    const ProjectSets544ab0::Entry* const entry = a_map.Find(a_project);
    if (entry && entry->second) {
        AnimationSets544050* const sets = entry->second;
        a_count = sets->QSize();
        const Context544050 context = { a_graph, a_variables };
        const std::uint32_t index = sets->Function544050(a_event, 0, context);
        if (index != BSTArrayBase::kNoIndex) {
            return &(*sets)[index];
        }
    }
    return nullptr;
}

// Makes room for a number of names; false without memory. The steps of Reserve in the merged bscore/BSTArray_11c15f0.h
// and unmapped/support/Ownerbc1ef0_bc1ef0.h, with a return of its own for missing memory.
inline bool ReserveIds544ab0(FileIds544ab0& a_out, std::uint32_t a_wanted)
{
    if (a_out.QAllocSize() < a_wanted) {
        if (!a_out.SetAllocSize(FileIds544ab0::Functor(&a_out), a_out.QAllocSize(), a_wanted, sizeof(BSResource::ID))) {
            return false;
        }
    }
    return true;
}

// Appends copies of some names; false without memory.
inline bool AppendIds544ab0(FileIds544ab0& a_out, const BSTArray<BSResource::ID, BSTArrayHeapAllocator>& a_files)
{
    const std::uint32_t wanted = a_out.QSize() + a_files.QSize();
    const bool          reserved = ReserveIds544ab0(a_out, wanted);
    if (reserved) {
        for (const BSResource::ID& file : a_files) {
            a_out.Add(file);
        }
    }
    return reserved;
}

// The names that are given for a project with a single animation set when that set does not fit.
extern BSTArray<BSResource::ID, BSTArrayHeapAllocator> g_defaultFiles32045d8;  // data at 0x32045d8

// Collects the animation files that the graphs of an actor need for an event.
class EventVisitor544ab0
{
public:
    BSContainer::ForEachResult Function544ab0(const BSTSmartPointer<BShkbAnimationGraph>& a_graph);  // compared: 0x544ab0

    const ProjectSets544ab0* projects;   // 00
    const Variables544050*   variables;  // 08
    FileIds544ab0*           files;      // 10
    const BSFixedString*     eventName;  // 18
    bool                     foundAll;   // 20; every graph so far had files
};
static_assert(offsetof(EventVisitor544ab0, eventName) == 0x18, "EventVisitor544ab0::eventName offset");
static_assert(offsetof(EventVisitor544ab0, foundAll) == 0x20, "EventVisitor544ab0::foundAll offset");
