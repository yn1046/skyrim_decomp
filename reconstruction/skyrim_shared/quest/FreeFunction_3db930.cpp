// Source exposure: mixed (the pinned image listing; community headers; sibling sources through the included headers; merged units of this project).
// Code origin: written from the pinned image listing; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// Adapted bodies: none
// 0x3db930 ForEachAlias_3db930
// CI hash: 0x3db930 ?ForEachAlias_3db930@@YA?AW4ForEachResult@BSContainer@@AEBV?$BSTArray@PEAVBGSBaseAlias@@VBSTArrayHeapAllocator@@@@AEBUClearCachedText@@@Z
// 0x3d31d0 Function3d31d0
// CI hash: 0x3d31d0 ?Function3d31d0@@YA?AW4ForEachResult@BSContainer@@AEBVTESQuest@@@Z
#include "FreeFunction_3db930.h"

// Hands every alias of the list to the functor.
BSContainer::ForEachResult ForEachAlias_3db930(const BSTArray<BGSBaseAlias*>& a_aliases, const ClearCachedText& a_functor)
{
    for (BGSBaseAlias* const alias : a_aliases) {
        a_functor(alias);
    }
    return BSContainer::ForEachResult::kContinue;
}

// Clear the cached text associated with each quest alias.
BSContainer::ForEachResult Function3d31d0(const TESQuest& quest)
{
    ClearCachedText clear;
    return ForEachAlias_3db930(quest.aliases, clear);
}
