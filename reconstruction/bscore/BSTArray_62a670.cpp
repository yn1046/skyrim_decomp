// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units, whose array headers also carry permitted sibling game code and 2013 map names; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), through BSTArray::CopyTo in the merged bscore/BSTArray_3c39c0.h; checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140790000_4_o2_mbstarrayheap.cpp:45
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// BSTArray::Add: SIBLING(fo4-private@1b765c70, author-permission)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x62a670 BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::CopyTo<BSTArrayHeapAllocator>
// CI hash: 0x62a670 ??$CopyTo@VBSTArrayHeapAllocator@@@?$BSTArray@U?$BSTTuple@VBSFixedString@@V1@@@VBSTArrayHeapAllocator@@@@QEBA_NAEAV0@@Z
// Adapted bodies: BSTArray::CopyTo
#include "BSTArray_62a670.h"

// Makes another list hold the same string pairs as this one. Pairs that a_to already has are overwritten, and the rest is
// appended or cut off. Returns false when a_to has to grow and there is no memory.
// BSTArray_3c39c0.h has a CopyTo of this form, with one result that is returned at the end. The one of the included BSTArray_ce0a20.h has
// the same two loops, which are written here with its iterators, but returns in the middle.
template <>
template <>
bool StringPairList::CopyTo(StringPairList& a_to) const
{
    bool copied = false;
    if (a_to.QSize() >= QSize()) {
        // Every pair has an old one to overwrite; SetSize then cuts off the old pairs left over.
        std::uint32_t overwritten = 0;
        for (ConstIterator pair = Begin(), last = End(); pair != last; ++pair) {
            a_to[overwritten++] = *pair;
        }
        a_to.SetSize(QSize());
        copied = true;
    } else if (a_to.Reserve(QSize())) {
        // The list grows: the old pairs are overwritten first, and the remaining ones are appended.
        const std::uint32_t oldSize = a_to.QSize();
        std::uint32_t       overwritten = 0;
        for (ConstIterator pair = Begin(), last = End(); pair != last; ++pair) {
            if (overwritten < oldSize) {
                a_to[overwritten++] = *pair;
            } else {
                a_to.Add(*pair);
            }
        }
        copied = true;
    }
    return copied;
}
