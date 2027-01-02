// Source exposure: mixed (community declarations, type names in the pinned image and sibling names through the included headers; the pinned image listing).
// Code origin: written from the pinned image listing, in the form of the merged unit at 0x1313750 (unmapped/support/Record1313750)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: the compared constructor, from Record1313750 (reconstruction/unmapped/support/Record1313750.cpp)
// Record1286b00, Source1286b00, SourceText1286b00, Room, unk00, text, category, kind, unk20, unk21, unk28, unk078, unk080, unk0D8, unk0E0, unk0E1, otherText, a_source: GUESS(low) STANDIN; the original owners are unknown
// BSStringT_5f8e60: from the included header, labelled there
// bnet::impl::FixedString, bnet::impl::StdAllocator: EXE_RTTI; defined in the included headers, that the texts are of this type is a guess
// RecordUpdates, LimitCategory_12b4a80, ValueChecks, Classify_12b4ab0: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../leaves/RecordUpdates.h"
#include "../../leaves/ValueChecks.h"
#include "BSStringT_5f8e60.h"
#include "FixedString_1349f30.h"

// Narrow text with room for Room characters in place.
template <std::size_t Room>
using SourceText1286b00 = bnet::impl::FixedString<Room, 1, 1, bnet::impl::StdAllocator<char>>;

// What a record is made from. Its category says which of the two texts the record gets.
struct Source1286b00
{
    SourceText1286b00<0x50> text;         // 000, guess: its room fills the space up to the next member
    std::uint32_t           kind;         // 070
    std::uint64_t           unk078;       // 078
    std::uint64_t           unk080[0xA];  // 080
    std::uint32_t           category;     // 0D0
    std::uint64_t           unk0D8;       // 0D8
    bool                    unk0E0;       // 0E0
    bool                    unk0E1;       // 0E1
    SourceText1286b00<1>    otherText;    // 0E8, its room is not known
};
static_assert(offsetof(Source1286b00, kind) == 0x70, "Source1286b00::kind offset");
static_assert(offsetof(Source1286b00, category) == 0xD0, "Source1286b00::category offset");
static_assert(offsetof(Source1286b00, otherText) == 0xE8, "Source1286b00::otherText offset");

// A copy of one of the two texts of the source and some of its fields, two of them as other numbers.
struct Record1286b00
{
    explicit Record1286b00(const Source1286b00& a_source);  // compared: 0x1286b00

    std::uint64_t    unk00;     // 00
    BSStringT_5f8e60 text;      // 08
    std::uint32_t    category;  // 18
    std::uint32_t    kind;      // 1C
    bool             unk20;     // 20
    bool             unk21;     // 21
    std::uint64_t    unk28;     // 28
};
static_assert(offsetof(Record1286b00, category) == 0x18, "Record1286b00::category offset");
static_assert(offsetof(Record1286b00, unk28) == 0x28, "Record1286b00::unk28 offset");
static_assert(sizeof(Record1286b00) == 0x30, "Record1286b00 size");
