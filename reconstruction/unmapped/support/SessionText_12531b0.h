// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original, from the pinned image listing; the two types were declared in the merged BSBethesdaPlatform_12531b0.h before.
// SPDX-License-Identifier: CC0-1.0
// FixedText_12531b0, SessionText_12531b0: GUESS(low) STANDIN
// c_str, GetText, a_text, unk00, g_emptyText1b58020, g_identifierFormat1acd550: GUESS(low)
// FixedText_1291880, buffer, data, length, capacity: from the included header, labelled there
#pragma once

#include <cstdint>

#include "FreeFunction_1291880.h"

extern const char g_emptyText1b58020[];         // data at 0x1b58020
extern const char g_identifierFormat1acd550[];  // data at 0x1acd550

// A text that keeps its characters inside the object: the merged string with a constructor and a destructor.
struct FixedText_12531b0 : FixedText_1291880
{
    FixedText_12531b0()
    {
        data = nullptr;
        length = 0;
        capacity = 0;
    }

    ~FixedText_12531b0()
    {
        data = nullptr;
        length = 0;
        capacity = 0;
    }

    const char* c_str() const { return data ? data : g_emptyText1b58020; }
};
static_assert(sizeof(FixedText_12531b0) == 0x38, "FixedText_12531b0 size");

// guess: keeps the identifier of the session. The merged State_1291880 has more of its members and names the callee Rebuild_1291880.
class SessionText_12531b0
{
public:
    void GetText(FixedText_12531b0& a_text);  // callee at 0x12915e0

    std::uint64_t unk00;  // 00
};
