// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; it follows the merged sister function in FreeFunction_d73ab0.cpp.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: Functiond73ba0 follows Functiond73ab0 of unmapped/support/FreeFunction_d73ab0.cpp (CC0-1.0)
// Functiond73ba0, NameRequestd73ba0, FormatValued73ba0, value, kind, formatter, a_binding, a_path, a_owner, a_name, a_value: GUESS(low); the offsets of the value are those of the copy that 0xd704a0 keeps
// StringView_d73ab0, LookupRequest_d73ab0, Element_d73ab0, Resolver_d73ab0, Owner_d73ab0, Binding_d73ab0: from FreeFunction_d73ab0.h, labelled there
#pragma once

#include "FreeFunction_d73ab0.h"

// A value with its kind and the formatter that is asked for it. Partial: here it is only the empty place a request points at.
struct FormatValued73ba0
{
    // Leaves the members unset.
    FormatValued73ba0() {}

    std::uint64_t value;      // 00
    std::uint8_t  kind;       // 08
    void*         formatter;  // 10
};
static_assert(sizeof(FormatValued73ba0) == 0x18, "FormatValued73ba0 size");

// A request for a name that comes without a value.
struct NameRequestd73ba0 : LookupRequest_d73ab0
{
    // Keeps only the address of the value, not a copy of it.
    NameRequestd73ba0(Owner_d73ab0* a_owner, const StringView_d73ab0& a_name, FormatValued73ba0&& a_value)
    {
        owner = a_owner;
        name = &a_name;
        context = &a_value;
    }
};

void Functiond73ba0(Binding_d73ab0* a_binding, const StringView_d73ab0& a_path);  // compared: 0xd73ba0
