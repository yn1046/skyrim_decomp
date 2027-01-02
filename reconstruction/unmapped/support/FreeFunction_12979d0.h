// Source exposure: mixed (the pinned image listing; through the included FreeFunction_1297da0.h and FixedVector_1404890.h, labelled there: community headers, CrashLogger PDB names and the public Fallout 4 sibling decompilation).
// Code origin: original reconstruction from the pinned image listing; the shared types come from the merged unit 0x1297da0 and from FixedVector_1404890.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// bnet::impl::FixedVector, push_back: from FixedVector_1404890.h, labelled there; HookAllocator12655f0: from std/HookAllocator12655f0.h, labelled there
// Function12979d0, Content_12979d0, Platforms_12979d0, name, platforms, description, kind, a_request, a_content: GUESS(low)
// Request_1297da0, modes, FixedText_1297da0, Optional_1297da0, ModePlatforms_1297da0, GetPlatforms_1297da0, g_empty_1297da0: from the included header, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "unmapped/support/FreeFunction_1297da0.h"
#include "unmapped/support/FixedVector_1404890.h"

using Platforms_12979d0 = bnet::impl::FixedVector<std::uint64_t, 9, 1, 1, HookAllocator12655f0<std::uint64_t>>;

// A content in the types of the online service. Unlike in the merged Filter_1297da0, the name and the platforms are always there.
struct Content_12979d0
{
    FixedText_1297da0<0x100>                  name;         // 000
    Platforms_12979d0                         platforms;    // 120
    Optional_1297da0<FixedText_1297da0<0x20>> description;  // 188
    Optional_1297da0<std::int32_t>            kind;         // 1D0
};
static_assert(offsetof(Content_12979d0, platforms) == 0x120, "Content::platforms offset");
static_assert(offsetof(Content_12979d0, description) == 0x188, "Content::description offset");
static_assert(offsetof(Content_12979d0, kind) == 0x1D0, "Content::kind offset");

void Function12979d0(const Request_1297da0& a_request, Content_12979d0& a_content);  // compared: 0x12979d0
