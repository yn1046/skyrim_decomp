// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers: community headers, CrashLogger PDB names and the public Fallout 4 sibling decompilation).
// Code origin: original, from the pinned image listing; the shared types come from the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Obj5ec450, Obj5ec450::Function5ec450, INIPrefSettingCollection::GetSubKey, SettingT::data, u: from the included headers, labelled there
// SessionText_12531b0, GetText, a_text, FixedText_12531b0, FixedText_1291880, Set, Format, c_str, SettingT, INIPrefSettingCollection, SavePreferences_665c30, GetPreferences_665c30, Guid13db6e0, CoCreateGuid, BSWin32SystemUtility, GetProcessUtility: from the included headers, labelled there
// first, second, third, fourth, JoinBytes, a_bytes: GUESS(low)
// g_guidWord20d5060, g_guidWord20d5078, g_guidWord20d5090, g_guidWord20d50a8, g_savedFormat1ad3450, g_savedName1ad3440, g_loadedFormat1ad34a0: GUESS(low)
#pragma once

#include <cstdint>

#include "SessionText_12531b0.h"
#include "FreeFunction_665c30.h"
#include "GuidString13db6e0.h"
#include "Obj5ec450.h"
#include "bsinput/BSWin32SystemUtility_1598ef0.h"
#include "bsmain/Setting_86b5d0.h"

// The four parts of the saved identifier, each a whole number in the preferences file.
extern SettingT<INIPrefSettingCollection> g_guidWord20d5060;  // data at 0x20d5060
extern SettingT<INIPrefSettingCollection> g_guidWord20d5078;  // data at 0x20d5078
extern SettingT<INIPrefSettingCollection> g_guidWord20d5090;  // data at 0x20d5090
extern SettingT<INIPrefSettingCollection> g_guidWord20d50a8;  // data at 0x20d50a8

extern const char g_savedFormat1ad3450[];   // data at 0x1ad3450
extern const char g_savedName1ad3440[];     // data at 0x1ad3440
extern const char g_loadedFormat1ad34a0[];  // data at 0x1ad34a0

// Joins four bytes to a number, the first byte highest.
inline std::uint32_t JoinBytes(const std::uint8_t* a_bytes)
{
    return (((((a_bytes[0] << 8) | a_bytes[1]) << 8) | a_bytes[2]) << 8) | a_bytes[3];
}
