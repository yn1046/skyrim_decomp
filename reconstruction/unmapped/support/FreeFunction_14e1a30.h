// Source exposure: mixed (the pinned image listing and its run-time type information; community declarations; CrashLogger PDB names; 2013 map names; through the included merged headers also FO4 PDB hints and sibling sources).
// Code origin: original reconstruction from the pinned image listing; declarations and container templates from the included headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: none in this unit; container and smart-pointer bodies come from the included headers, labelled there.
// emptyStateName33d3b50, g_missingStateFmt1b2e628, g_duplicateFmt1b2e670, g_nativeOverrideFmt1b2e6e0, g_nativeMismatchFmt1b2e750: GUESS(low)
// FunctionMap_14e1a30, StateMap_14e1a30, LinkedObject_14e1a30, Function14e1a30, unk00, name, unk10, emptyStateFunctions, namedStates, a_linker, a_func, a_dest, Key, T, a_key, a_value, hash, found, entry: GUESS(low) STANDIN
// BSScript, LinkerProcessor, IFunction, ErrorLogger, BSFixedString, BSTSmartPointer, BSTHashMap, BSTScatterTable, NoOpPreviousValueFunctor, FormatString, HaveSameSignature, errorHandler, GetCRC32, Lookup: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "bsscript/LinkerProcessor_14de860.h"

extern const BSFixedString emptyStateName33d3b50;     // data at 0x33d3b50
extern const char g_missingStateFmt1b2e628[];        // data at 0x1b2e628
extern const char g_duplicateFmt1b2e670[];           // data at 0x1b2e670
extern const char g_nativeOverrideFmt1b2e6e0[];      // data at 0x1b2e6e0
extern const char g_nativeMismatchFmt1b2e750[];      // data at 0x1b2e750

// noinline: the target calls this table insertion out of line at 0x14e26e0.
extern template bool BSTScatterTable<BSFixedString, BSTSmartPointer<BSScript::IFunction>>::SetAtImpl(
    const BSFixedString&,
    const BSTSmartPointer<BSScript::IFunction>&,
    NoOpPreviousValueFunctor<BSTSmartPointer<BSScript::IFunction>>&);

// Looks up a_key in the scatter table and copies its value into a_value; returns whether the key was found.
template <class Key, class T>
// noinline: 0x14e1a30 calls 0x14e3fe0 and 0x14e4080 out of line, while benefiting from intra-TU alias analysis.
__declspec(noinline) bool BSTHashMap<Key, T>::Lookup(const Key& a_key, T& a_value) const
{
    std::uint32_t hash;
    GetCRC32(hash, reinterpret_cast<std::uint64_t>(a_key.value));
    bool found = false;
    if (this->_entries) {
        const auto* entry = &this->_entries[hash & (this->_capacity - 1)];
        if (entry->next) {
            do {
                if (entry->key.value == a_key.value) {
                    a_value = entry->value;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != this->_sentinel);
        }
    }
    return found;
}

using FunctionMap_14e1a30 = BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::IFunction>>;
using StateMap_14e1a30 = BSTHashMap<BSFixedString, FunctionMap_14e1a30*>;

// Partial view of the script object descriptor being populated with linked functions.
struct LinkedObject_14e1a30
{
    std::uint64_t       unk00;                // 000
    BSFixedString       name;                 // 008
    std::uint8_t        unk10[0x138];         // 010
    FunctionMap_14e1a30 emptyStateFunctions;  // 148
    StateMap_14e1a30    namedStates;          // 178
};
static_assert(offsetof(LinkedObject_14e1a30, name) == 0x008, "LinkedObject_14e1a30::name offset");
static_assert(offsetof(LinkedObject_14e1a30, emptyStateFunctions) == 0x148, "LinkedObject_14e1a30::emptyStateFunctions offset");
static_assert(offsetof(LinkedObject_14e1a30, namedStates) == 0x178, "LinkedObject_14e1a30::namedStates offset");

// Validates and registers a linked function in the target object's empty or named state map.
bool Function14e1a30(
    BSScript::LinkerProcessor*                 a_linker,
    const BSTSmartPointer<BSScript::IFunction>& a_func,
    LinkedObject_14e1a30*                      a_dest);  // compared: 0x14e1a30
