// Source exposure: mixed (the pinned image listing; merged units; CrashLogger PDB names; the Fallout 4 sibling decompilation, read for comparison).
// Code origin: original reconstruction, checked against the pinned image; nothing is taken from the Fallout 4 code, whose function has other members.
// SPDX-License-Identifier: CC0-1.0
// UI_Button3::ctor: CRASHLOGGER_PDB(59818@2026.10.24)
// UI_Button3 and its members: from skyrim/interface/UI_Button3.h, labelled there
// UI_element, UIRect, active, kind, a_parent, a_id, a_bounds: from skyrim/interface/UI_element.h, labelled there
// kAcceptSoundSetting, kOpaqueWhite, kFaintWhite, kOpaqueGrey: GUESS(low)
#pragma once

#include <cstdint>

// UI_Button3::UI_Button3 compared: 0x15f2370
#include "UI_Button3.h"

// The value of UI_Button3::sound for which UI_Button3::Press plays the accept sound.
constexpr std::int32_t kAcceptSoundSetting = 1;

// The colours of a new button. The highest byte is the alpha.
constexpr std::uint32_t kOpaqueWhite = 0xFFFFFFFF;
constexpr std::uint32_t kFaintWhite = 0x89FFFFFF;
constexpr std::uint32_t kOpaqueGrey = 0xFF666666;
