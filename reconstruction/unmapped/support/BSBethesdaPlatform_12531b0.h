// Source exposure: binary-analysis (the pinned image listing and its run-time type information).
// Code origin: original, from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// BSBethesdaPlatform_12531b0: EXE_RTTI STANDIN; a partial view of BSPlatform::BSBethesdaPlatform
// enabled, bEnablePlatform: as in the merged BSBethesdaPlatform_1253010.h and BSBethesdaPlatform_12543a0.h, labelled there
// GetSessionId, a_text, unk08, unk0B, session: GUESS(low)
// FixedText_12531b0, SessionText_12531b0, GetText, g_identifierFormat1acd550, data, length, capacity, c_str, g_emptyText1b58020, QueryResult, kFound, kUnk3, kUnk4, BSString, Format, result, text, Set: from the included headers, labelled there
#pragma once

#include "SessionText_12531b0.h"
#include "TextJoiner_1542e0.h"
#include "bsscript/GameFunctions_380b50.h"

#include <cstddef>
#include <cstdint>

// The platform with the members that this function reads. A partial view; none of the merged views of BSPlatform::BSBethesdaPlatform has both the flag at 0A
// and the session. The merged GameFunctions_380b50.h declares the function as Function12531b0.
class BSBethesdaPlatform_12531b0
{
public:
    virtual ~BSBethesdaPlatform_12531b0();  // 00

    QueryResult GetSessionId(BSString& a_text);  // compared: 0x12531b0

    std::uint8_t        unk08;            // 08
    bool                enabled;          // 09
    bool                bEnablePlatform;  // 0A
    std::uint8_t        unk0B[77];        // 0B
    SessionText_12531b0 session;          // 58
};
static_assert(offsetof(BSBethesdaPlatform_12531b0, session) == 0x58, "session offset");
