// Source exposure: mixed (community declarations, type names in the pinned image and sibling names through the included headers; the pinned image listing).
// Code origin: written from the pinned image listing, in the form of the merged unit at 0x1313750 (unmapped/support/Record1313750)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: the compared constructor, from Record1313750 (reconstruction/unmapped/support/Record1313750.cpp)
// Record1286a00, unk00, first, second, a_source: GUESS(low) STANDIN; the original owner is unknown
// RangeItem1264fd0: from the included header, labelled there; that the source is one of these is a guess, its lists have the same step
// BSStringT_5f8e60: from the included header, labelled there
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "BSStringT_5f8e60.h"
#include "RangeItem1264fd0.h"

// A number and copies of two texts, one of them as a standard string.
struct Record1286a00
{
    explicit Record1286a00(const RangeItem1264fd0& a_source);  // compared: 0x1286a00

    std::uint64_t    unk00;   // 00
    BSStringT_5f8e60 first;   // 08
    std::string      second;  // 18
};
static_assert(offsetof(Record1286a00, first) == 0x08, "Record1286a00::first offset");
static_assert(offsetof(Record1286a00, second) == 0x18, "Record1286a00::second offset");
static_assert(sizeof(Record1286a00) == 0x38, "Record1286a00 size");
