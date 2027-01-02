// Source exposure: mixed (community headers; the public Fallout 4 sibling through the included shared header; the pinned image listing).
// Code origin: written from the pinned image listing; the read through the thread-safe handle follows TESFile::ReadFormHeader of TESFile.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// g_threadSafeFiles, g_tes4RecordType: GUESS(low); the names the merged TESFile.cpp gives them
// ByteOrder, ByteOrder::Swap: from bscore/ByteOrder.h, labelled there
// ChunkHeader1ce180, TESFile_1ce180, kLongChunkType: from TESFile_1ce180.h, labelled there
// kCompressedFlag, kChunkHeaderSize: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "TESFile.h"
#include "TESFile_1ce180.h"
#include "bscore/ByteOrder.h"

extern bool          g_threadSafeFiles;  // data at 0x2077fe8
extern std::uint32_t g_tes4RecordType;   // data at 0x2078250
