// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units, whose array headers also carry permitted sibling game code and 2013 map names; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), through BSTArray::CopyTo in the merged bscore/BSTArray_3c39c0.h; checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140790000_4_o2_mbstarrayheap.cpp:45
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// BSTArray::Add: SIBLING(fo4-private@1b765c70, author-permission)
// BSTArray::CopyTo: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// StringPair, StringPairList, a_to, copied, overwritten, oldSize, pair, last: GUESS(low)
#pragma once

#include "bscore/BSFixedString.h"
#include "bscore/BSTArray_ce0a20.h"
#include "bscore/BSTTuple_65a5d0.h"

// Two pooled strings that belong together.
using StringPair = BSTTuple<BSFixedString, BSFixedString>;

// A growing list of string pairs.
using StringPairList = BSTArray<StringPair, BSTArrayHeapAllocator>;

// noinline: own body at 0x62e350, compared by the merged unit unmapped/support/FreeFunction_62e350.cpp; the image calls it out of line
extern template std::uint32_t StringPairList::Add(const StringPair&);  // callee at 0x62e350

// Makes a_to hold the same pairs as this list; false without memory.
template <>
template <>
bool StringPairList::CopyTo(StringPairList& a_to) const;  // compared: 0x62a670
