// Source exposure: mixed (merged units; community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original declarations for the merged class UI_detailsPage, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// UI_detailsPage::AskDownloadAgain, DownloadAgain: GUESS(low); declared in UI_detailsPage.h; the callback starts a download as Download does, but sets the flag that Download clears
// g_surePromptDownloadAgain, text, middle, kGetButton: GUESS(low); the key and the callback are inferred from the order of the neighbouring keys and functions
#pragma once

#include "UI_detailsPage.h"
#include "UI_detailsPage_15c6260.h"

extern const char g_surePromptDownloadAgain[];  // data at 0x1b58898, the key of the question
