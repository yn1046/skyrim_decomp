// Source exposure: mixed (the pinned image listing; community declarations; through the included headers, sibling sources and sibling symbol maps named there).
// Code origin: original reconstruction from the pinned image listing, with the containers of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x544ab0 EventVisitor544ab0::Function544ab0
// Adapted bodies: ReserveIds544ab0 has the steps of Reserve, and AppendIds544ab0 those of AppendTo, in the merged bscore/BSTArray_11c15f0.h
#include "EventVisitor544ab0_544ab0.h"

// Adds the animation files that one graph needs for the event and notes whether there were any.
BSContainer::ForEachResult EventVisitor544ab0::Function544ab0(const BSTSmartPointer<BShkbAnimationGraph>& a_graph)
{
    bool                      found = false;
    const BSFixedString       project = a_graph ? a_graph->projectName : EmptyString17eed0();
    std::uint32_t             count = 0;
    const AnimationSet544050* set = FindSet(project, *eventName, *projects, variables, a_graph._ptr, count);
    if (set) {
        found = Function544ec0(&set->files, files);
    } else if (eventName->HasValue() && count == 1) {
        found = AppendIds544ab0(*files, g_defaultFiles32045d8);
    }
    foundAll = foundAll && found;
    return BSContainer::ForEachResult::kContinue;
}
