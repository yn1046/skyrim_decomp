// Source exposure: mixed (CrashLogger PDB names through the included headers; the Fallout 4 sibling momusdigital/f4_decomp@ac7151ed through FixedVector_1404890.h; type names in the pinned image; the pinned image listing).
// Code origin: an instantiation of the erase of FixedVector_1404890.h, which is adapted from that sibling; the record follows TextRecord141af80 of unmapped/support/TextOrder141a1e0.h
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: FixedVector::erase, in FixedVector_1404890.h and named there (CC0-1.0); the layout and the defaulted move of TextRecord141af80, from unmapped/support/TextOrder141a1e0.h (CC0-1.0)
// TextRecord141af80, text000, text048, unk0A8: GUESS(low) STANDIN; the original owner is unknown
// Records141bae0: GUESS(low) STANDIN; the list whose clear is the merged 0x141ba40. That it has sixteen places is read from the function at 0x141bd20, which adds a record
// a_first, a_last, a_target, a_other: GUESS(low)
// bnet::impl::FixedVector, erase, clear: from FixedVector_1404890.h, labelled there; GrowthAllocator: from GrowthAllocator.h, labelled there; RecordText1364860: from TextRecord1378d60.h, labelled there
// std::_Move_unchecked1, std::_General_ptr_iterator_tag: OBSERVED; names of the standard library
#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>

#include "FixedVector_1404890.h"
#include "GrowthAllocator.h"
#include "TextRecord1378d60.h"

// Two short texts and a number. Declared again because the merged TextOrder141a1e0.h, TextRecord141af80.h and
// TextRecord141af80_1419660.h leave the destructor to the compiler, and the list calls the one at 0x141af00.
class TextRecord141af80
{
public:
    // noexcept: the exception data of the move at 0x141af80 marks it as a function that cannot throw.
    TextRecord141af80& operator=(TextRecord141af80&& a_other) noexcept = default;
    ~TextRecord141af80();  // callee at 0x141af00, merged as the destructor of Owner141af00

    RecordText1364860<0x28> text000;  // 000
    RecordText1364860<0x40> text048;  // 048
    std::uint16_t           unk0A8;   // 0A8
};
static_assert(offsetof(TextRecord141af80, text048) == 0x48, "TextRecord141af80::text048 offset");
static_assert(offsetof(TextRecord141af80, unk0A8) == 0xA8, "TextRecord141af80::unk0A8 offset");
static_assert(sizeof(TextRecord141af80) == 0xB0, "TextRecord141af80 size");

// The merged RecordArray_141b8b0 in FreeFunction_141b8b0.h is a view of this list.
using Records141bae0 = bnet::impl::FixedVector<TextRecord141af80, 16, 1, 1, GrowthAllocator<TextRecord141af80>>;
static_assert(sizeof(Records141bae0) == 0xB20, "Records141bae0 size");

// noinline: the image calls this move of the library out of line at 0x1419870; TextRecord141af80_1419870.cpp compiles that address.
extern template TextRecord141af80* std::_Move_unchecked1(TextRecord141af80* a_first, TextRecord141af80* a_last, TextRecord141af80* a_target, std::_General_ptr_iterator_tag);  // callee at 0x1419870

// noinline: the image calls this clear out of line at 0x141ba40; InlineArray_1274700.cpp compiles that address.
template <>
void Records141bae0::clear();  // callee at 0x141ba40

extern template TextRecord141af80* Records141bae0::erase(TextRecord141af80*, TextRecord141af80*);  // compared: 0x141bae0
