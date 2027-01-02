// Source exposure: mixed (community headers and the Fallout 4 sibling source through the included headers; CrashLogger PDB names through them; the pinned image's RTTI, std::function tables and listing).
// Code origin: original, written from the pinned image listing; the class is declared in the merged BNETRequester_5f9d00.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSPlatform::Vccs::BundlePreviewInfo, StdElement1287910: from the included header, labelled there; the constructor is declared there too
// BSStringT_5f8e60, _data, _size, _capacity, Set, c_str: from the headers that BNETRequester_5f9d00.h includes, labelled there
// a_other: GUESS(low)
// std::vector<>::_Emplace_reallocate, std::string::assign: the C++ standard library
#pragma once

#include "BNETRequester_5f9d00.h"

// noinline: the target calls this at 0x1287910 out of line.
extern template StdElement1287910* std::vector<StdElement1287910>::_Emplace_reallocate<const StdElement1287910&>(StdElement1287910* const, const StdElement1287910&);

// noinline: the target calls this at 0x10d1b0 out of line.
extern template std::string& std::string::assign(const char*, std::size_t);

// Copies the text.
// inline: the merged header only declares it; the compared constructor contains it in the copies of unkC0 and unkF0.
inline BSStringT_5f8e60::BSStringT_5f8e60(const BSStringT_5f8e60& a_other) : _data(nullptr), _size(0), _capacity(0)
{
    Set(a_other.c_str());
}
