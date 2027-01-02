// Source exposure: mixed (community declarations, type names in the pinned image and sibling names through the included headers; the pinned image listing).
// Code origin: written from the pinned image listing, in the form of the merged unit at 0x1313750 (unmapped/support/Record1313750)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1286b00 Record1286b00::Record1286b00
// Adapted bodies: the compared constructor, from Record1313750 (reconstruction/unmapped/support/Record1313750.cpp)
// kOtherTextCategory: GUESS(low)
// The other names are as labelled in the header.
#include "Record1286b00.h"

// The category whose sources have their text in the second place.
constexpr std::uint32_t kOtherTextCategory = 2;

// Copies the text that goes with the category and the fields. The category and the kind are passed through the two functions that
// map them to the numbers a record uses.
Record1286b00::Record1286b00(const Source1286b00& a_source) :
    unk00(a_source.unk078),
    text(a_source.category == kOtherTextCategory ? a_source.otherText.data() : a_source.text.data()),
    category(RecordUpdates::LimitCategory_12b4a80(a_source.category)),
    kind(ValueChecks::Classify_12b4ab0(a_source.kind)),
    unk20(a_source.unk0E0),
    unk21(a_source.unk0E1),
    unk28(a_source.unk0D8)
{
}
