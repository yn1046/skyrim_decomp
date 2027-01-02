// Source exposure: mixed (names and declarations from the sibling momusdigital/f4_decomp@ac7151ed; community headers; CrashLogger PDB names; names in merged units of this repository; the pinned image listing).
// Code origin: declarations only, nearly all of them in the included header
// SPDX-License-Identifier: CC0-1.0
// MiddleHighUtil, InitLoadGame_QueuedItems, arpItems, apLoadGameBuffer: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// g_player3230778, kMiddleHighProcessContext: GUESS(low); as in the merged skyrim/ai/AIProcess_6ed650.h and skyrim/ai/AIProcess_6fc830.h
// The classes: from skyrim/ai/AIProcess_709000.h, labelled there
#pragma once

#include "AIProcess_709000.h"
#include "bscore/AutoMemContext.h"

// The memory context that the data of the middle high process level is charged to.
constexpr std::uint32_t kMiddleHighProcessContext = 0x71;

extern PlayerCharacter* g_player3230778;  // external: 0x3230778

namespace MiddleHighUtil
{
    // Brings the objects that wait to be equipped back to work after a saved game is read.
    void InitLoadGame_QueuedItems(QueuedItem*& arpItems, BGSLoadFormBuffer* apLoadGameBuffer);  // external: 0x7341d0
}
