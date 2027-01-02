// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: original, from the pinned image listing; the class comes from the included merged header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// bhkShape::SaveBinary: CRASHLOGGER_PDB(59818@2026.10.24); CrashLogger name without its old-build address suffix
// SwapsBytes, settings, created: GUESS(low)
#pragma once

#include "bhkConvexTranslateShape_10ad790.h"
#include "bscore/ByteOrder.h"

// Whether the saved file keeps its numbers in the other byte order than this machine, which is little-endian.
inline bool SwapsBytes(const NiStream& a_stream)
{
    return a_stream.saveLittleEndian != true;
}
