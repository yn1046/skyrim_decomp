// Source exposure: mixed (the Fallout 4 sibling decompilation, only through the merged String_cfdd30.h; community headers; CrashLogger PDB names; Skyrim LE symbol map; merged units; the pinned image listing).
// Code origin: original reconstruction checked against the pinned image, following the merged FormatRectangle of FreeFunction_da75e0.cpp
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// FormatPoint, g_textXLabel, g_textYLabel, g_textCloseParen1b5a664: GUESS(low); the texts are named after what they say
#pragma once

#include "../../thirdparty/scaleform/GASPointProto_dad2b0.h"
#include "FormatString_da75e0.h"

extern const char g_textXLabel[];             // data at 0x1a31d74; opens the bracket and names the first coordinate
extern const char g_textYLabel[];             // data at 0x1a31d78; separates the two and names the second
extern const char g_textCloseParen1b5a664[];  // data at 0x1b5a664; closes the bracket

void FormatPoint(const GASFnCall& a_call);  // compared: 0xdadbe0
