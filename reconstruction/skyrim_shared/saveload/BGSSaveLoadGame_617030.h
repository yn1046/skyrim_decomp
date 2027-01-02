// Source exposure: mixed (the Fallout 4 sibling decompilation; CrashLogger PDB names; compared functions from the pinned image).
// Code origin: written from the pinned listing of this one function; no upstream body adapted.
// SPDX-License-Identifier: CC0-1.0
// BGSSaveLoadGame: GUESS(low)
// BGSSaveLoadGame::ClearChanges: CRASHLOGGER_PDB(59818@2026.10.24)
// BGSSaveLoadGame::Function615af0, ::flags340, a_arg: GUESS(low)
// BGSSaveLoadGame::Function617f20, a_formID: GUESS(low); as in BGSSaveLoadGame_617f20.h
// BGSSaveLoadGame::GetChange: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// a_form, a_changes: GUESS(low)
// gBGSSaveLoadGame: GUESS(low); as in the merged TESPackage_496dd0.h
#pragma once

#include <cstdint>
#include <cstddef>

class TESForm;

// external: change-clearing helper at 0x613850 (name is a guess; no community or PDB name for it).
void BGSSaveLoadGameClearHelper_613850(void* a_target, std::uint32_t a_flag);

class BGSSaveLoadGame
{
public:
    void ClearChanges(std::uint32_t a_flag);  // compared: 0x617030
    int  Function617f20(unsigned a_formID);   // callee at 0x617f20
    // Whether the save holds any of these changes of the form.
    bool GetChange(TESForm* a_form, std::uint32_t a_changes) const;  // callee at 0x616dc0
    void Function615af0(bool a_arg);          // callee at 0x615af0, declared only

    std::uint8_t _pad_0x00[0x330];
    void* field_330;  // +0x330
    void* field_338;  // +0x338
    std::uint32_t flags340;  // +0x340
};
static_assert(offsetof(BGSSaveLoadGame, field_330) == 0x330, "field_330 offset");
static_assert(offsetof(BGSSaveLoadGame, field_338) == 0x338, "field_338 offset");

extern BGSSaveLoadGame* gBGSSaveLoadGame;  // data at 0x3223e18
