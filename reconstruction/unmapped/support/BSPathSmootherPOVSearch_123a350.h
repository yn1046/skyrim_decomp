// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and community declarations; sibling bodies through the merged bscore/BSTArray_3c39c0.h, the sibling momusdigital/f4_decomp and fo4-private among them).
// Code origin: original reconstruction from the pinned image listing; PathSmootherEnd follows the merged BSPathSmootherPOVSearch_1238b90.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: BSTArray::GetItemIndex, Add, DestructItems and Clear, which the unit runs through the merged bscore/BSTArray_3c39c0.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:48 BSTArray::GetItemIndex (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:37 BSTArray::Add (CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 BSTArray::Add (author-permission)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 BSTArray::DestructItems, BSTArray::Clear (CC0-1.0)
// BSTArray::GetItemIndex, BSTArray::DestructItems, BSTArray::Clear: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); bodies run through the merged bscore/BSTArray_3c39c0.h
// BSTArray::Add: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0) SIBLING(fo4-private@1b765c70, author-permission); through the same header
// BSPathSmootherPOVSearch: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN; a partial view
// PathSmootherEnd, PathSmootherEnd::state, PathSmootherEnd::position, PathSmootherEnd::distance, PathSmootherEnd::unk14, PathSmootherEnd::unk30, PathSmootherEnd::unk34, PathSmootherEnd::unk38, PathSmootherEnd::unk40, PathSmootherEnd::operator new: GUESS(low) STANDIN; a view declared again, as in unmapped/support/BSPathSmootherPOVSearch_1238b90.h
// PathAgent123b640, radius (unmapped/support/BSPathSmootherPOVSearch_123b640.h), Marker_11d4880, Mark, g_marker3250778 (unmapped/support/FreeFunction_11d4880.h): GUESS(low) STANDIN; labelled there
// PathPoint123a350, PathCorridorEntry123a350, navmesh, position, offset, agent, corridor, arrays, Function123a350, GatherPoints, kDistanceMargin: GUESS(low)
// BSScrapArray (bscore/BSTArray_3c39c0.h), NiPoint3, g_zeroPoint331c458 (gamebryo/nimain/NiQuatTransform.h): from those headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../../bscore/BSTArray_3c39c0.h"
#include "../../bscore/ScrapHeapAllocator1d04c0.h"
#include "../../gamebryo/nimain/NiQuatTransform.h"
#include "../../skyrim_shared/pathfinding/BSNavmesh.h"

// guess: what the search knows of the actor that will walk the path.
struct PathAgent123b640
{
    std::uint8_t unk00[0xC0];  // 00
    float        radius;       // C0
};

// One point of a search, kept in the thread's scrap heap.
struct PathSmootherEnd
{
    // Starts at the zero point with no state yet.
    PathSmootherEnd() : state(-1), position(g_zeroPoint331c458), distance(0.0f), unk30(1.0f), unk34(-1), unk38(-1), unk40(nullptr) {}

    // The points come from the scrap heap of the running thread.
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().GetThreadScrapHeap(0)->Allocate(a_size, 8);
    }

    std::int32_t  state;          // 00
    NiPoint3      position;       // 04
    float         distance;       // 10; guess: how far the path stays away from the position
    std::uint32_t unk14[7];       // 14
    float         unk30;          // 30
    std::int32_t  unk34;          // 34
    std::int32_t  unk38;          // 38
    void*         unk40;          // 40
};
static_assert(sizeof(PathSmootherEnd) == 0x48, "PathSmootherEnd size");

// A point near one mesh, with a distance of its own.
struct PathPoint123a350
{
    NiPoint3 position;  // 00
    float    offset;    // 0C
};
static_assert(sizeof(PathPoint123a350) == 0x10, "PathPoint123a350 size");

// One step of the way over the meshes.
struct PathCorridorEntry123a350
{
    BSNavmesh*   navmesh;     // 00
    std::uint8_t unk08[0x18];  // 08
};
static_assert(sizeof(PathCorridorEntry123a350) == 0x20, "PathCorridorEntry123a350 size");

class BSPathingLocation;

// The object behind a global that other units mark locations on. The merged FreeFunction_11d4880.h declares its first two
// slots; that header cannot be included beside BSNavmesh.h, so this view stands in for it and adds the third.
class Marker_11d4880
{
public:
    virtual ~Marker_11d4880();                                                                   // 00
    virtual void Mark(const BSPathingLocation& a_location, float a_value);                       // 01
    virtual void GatherPoints(const void* a_info, BSScrapArray<PathPoint123a350>& a_outPoints);  // 02
};

extern Marker_11d4880* g_marker3250778;  // data at 0x3250778

// guess: the margin added to the agent's radius and the point's own distance; constant data of the game, unit not known.
constexpr float kDistanceMargin = 5.0f;

class BSPathSmootherPOVSearch
{
public:
    virtual ~BSPathSmootherPOVSearch();  // 00

    // Makes a point for each point near the meshes of the way, each mesh once.
    void Function123a350();  // compared: 0x123a350

    std::uint8_t                   unk008[0x1A0];  // 008
    PathAgent123b640*              agent;          // 1A8
    std::uint8_t                   unk1B0[0x58];   // 1B0
    BSScrapArray<PathCorridorEntry123a350>* corridor;  // 208
    std::uint8_t                   unk210[0x10];   // 210
    BSScrapArray<PathSmootherEnd*> arrays[6];      // 220
};
static_assert(offsetof(BSPathSmootherPOVSearch, agent) == 0x1A8, "BSPathSmootherPOVSearch::agent offset");
static_assert(offsetof(BSPathSmootherPOVSearch, corridor) == 0x208, "BSPathSmootherPOVSearch::corridor offset");
static_assert(offsetof(BSPathSmootherPOVSearch, arrays) == 0x220, "BSPathSmootherPOVSearch::arrays offset");
