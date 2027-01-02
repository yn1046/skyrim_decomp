// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names and layout; community headers; the public Fallout 4 sibling decompilation).
// Code origin: the free list, its allocation and the push are adapted from the public Fallout 4 sibling and checked against the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:252
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:260
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142740000_e_f4.cpp:272
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141370000_9_o2.cpp:674
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141370000_9_o2.cpp:692
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141380000_1_o2.cpp:663
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142760000_4_o2.cpp:457
// 0x9f12c0 BSTCommonLLMessageQueue<BSTSmartPointer<SkyrimScript::DelayFunctor>>::DoTryPush
// CI hash: 0x9f12c0 ?DoTryPush@?$BSTCommonLLMessageQueue@V?$BSTSmartPointer@VDelayFunctor@SkyrimScript@@UBSTSmartPointerIntrusiveRefCount@@@@@@MEAA_NAEBV?$BSTSmartPointer@VDelayFunctor@SkyrimScript@@UBSTSmartPointerIntrusiveRefCount@@@@@Z
// The adapted bodies named below: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// Adapted bodies: BSTFreeList::Lock, BSTFreeList::Unlock, BSTFreeList::Allocate, BSTFreeListElem::ConstructElem and BSTCommonLLMessageQueue::DoTryPush, from the f4_decomp sibling (CC0-1.0); the destructor of BSTSmartPointer runs through the included header, whose own lines credit it
#include "BSTCommonLLMessageQueue_9f12c0.h"

// Puts a script call that waits for its turn at the end of the queue.
template bool BSTCommonLLMessageQueue<DelayFunctorPtr>::DoTryPush(const DelayFunctorPtr&);
