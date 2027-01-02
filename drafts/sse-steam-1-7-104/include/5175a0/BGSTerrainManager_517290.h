// Source exposure: mixed (pinned image listing; CrashLogger PDB names; Fallout 4 layout hints; sibling symbol map; the public Fallout 4 decompilation f4_decomp).
// Code origin: original, from the pinned image listing; names also from the CrashLogger PDB.
// SPDX-License-Identifier: CC0-1.0
// BGSTerrainManager, AllotChildNodes: CRASHLOGGER_PDB(59818@2026.10.24)
// pChildNodeBufferCurr, pChildNodeBufferEnd: SYMBOLS(fo4-pdb)
// BGSTerrainNode, minCellX, minCellY, maxLevel, minLevel, rootLevel, updateNodes: CRASHLOGGER_PDB(59818@2026.10.24)
// uiNodeCount: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); src/f4staging/f4blk_1407c0000_4_f4.cpp:44
// BSTArray, BSTArrayHeapAllocator: from bscore/BSTArray_ce0a20.h, labelled there
// unk00, unk08, unk10, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0: GUESS(low); unknown fields named by their offsets
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../../../reconstruction/bscore/BSTArray_ce0a20.h"

class BGSTerrainNode;

class BGSTerrainManager
{
public:
    std::uint8_t* AllotChildNodes();

    std::uint64_t unk00;                  // 00
    std::uint64_t unk08;                  // 08
    std::uint64_t unk10;                  // 10
    std::int16_t  minCellX;               // 18
    std::int16_t  minCellY;               // 1A
    std::uint32_t maxLevel;               // 1C
    std::uint32_t minLevel;               // 20
    std::uint32_t rootLevel;              // 24
    std::uint64_t unk28;                  // 28
    std::uint64_t unk30;                  // 30
    std::uint64_t unk38;                  // 38
    std::uint64_t unk40;                  // 40
    std::uint64_t unk48;                  // 48
    std::uint64_t unk50;                  // 50
    std::uint64_t unk58;                  // 58
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> updateNodes;  // 60
    std::uint64_t unk78;                  // 78
    std::uint64_t unk80;                  // 80
    std::uint64_t unk88;                  // 88
    std::uint64_t unk90;                  // 90
    std::uint64_t unk98;                  // 98
    std::uint64_t unkA0;                  // A0
    std::uint64_t unkA8;                  // A8
    std::uint64_t unkB0;                  // B0
    std::uint8_t* pChildNodeBufferCurr;   // B8
    std::uint8_t* pChildNodeBufferEnd;    // C0
    std::uint32_t uiNodeCount;            // C8
};
static_assert(offsetof(BGSTerrainManager, updateNodes) == 0x60, "updateNodes offset");
static_assert(offsetof(BGSTerrainManager, pChildNodeBufferCurr) == 0xB8, "pChildNodeBufferCurr offset");
static_assert(offsetof(BGSTerrainManager, pChildNodeBufferEnd) == 0xC0, "pChildNodeBufferEnd offset");
