// Source exposure: mixed (the pinned image listing and its run-time type information; the public sibling decompilation, through merged units; community declarations and CrashLogger PDB names through the included headers).
// Code origin: reconstructed from the pinned image listing with adapted bodies as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations through Pathing_4d7ac0.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x4f0bd0 NavMeshSearchMultipleGoals::BuildNodePath
// CI hash: 0x4f0bd0 ?BuildNodePath@NavMeshSearchMultipleGoals@@QEAAHAEBUBSFastNavmeshTriLocation@@AEAV?$BSScrapArray@VBSPathingLocation@@@@AEAV?$BSScrapArray@UBSFastNavmeshTriLocation@@@@AEAV?$BSScrapArray@UBSFastNavmeshEdgeHandle@@@@AEAUINavmeshSearchFilterSet@@@Z
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140780000_3_o2.cpp:1236 (node creation, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424f0000_d_o2.cpp:1061 (AddNode, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142510000_a_f2.cpp:129 (AddStartNode and BSFastNavmeshTriLocation::Key, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140010000_c_o2.cpp:268 (GetCenter, by way of the merged BSNavmeshRaycast.h and Pathing_4d7ac0.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140780000_c_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3ops.cpp:263 resembles NavMeshSearchMultipleGoals::BuildNodePath (found by the origin check and read after the match; names and the type of the start were taken from it, no body was adapted from it; CC0-1.0)
// Adapted bodies: StartNodeFor and StartTriangle follow AddNode and AddStartNode of the merged BSNavmeshSearch_11ff790.h, as in the merged NavMeshSearchHide_4eded0.h; Search, Key and CopyConstructNodeHelper run from BSNavmeshSearch_11ff790.h, GetTriangleCenter and the NiPoint3 members from Pathing_4d7ac0.h and the containers from bscore/BSScrapArray.h, each credited there (CC0-1.0)
// TriangleKey: follows BSFastNavmeshTriLocation::Key of BSNavmeshSearch_11ff790.h, here for a triangle that is not in a location yet
// kNoGoal, kNoKey, TriangleKey, AddKey, a_navMesh, a_triangle, a_keys, a_key, index, goalSet, navMesh, triangle, found: GUESS(low)
#include "NavMeshSearchMultipleGoals_4f0bd0.h"

constexpr std::int32_t  kNoGoal = -1;
constexpr std::uint32_t kNoKey = 0xFFFFFFFF;

// The number of a triangle: the navmesh in the high half, the triangle in the low half.
static inline std::uint32_t TriangleKey(BSNavmesh* a_navMesh, std::uint16_t a_triangle)
{
    return a_navMesh->QNavmeshID() << 16 | a_triangle;
}

// Appends a key to an array that has room for it.
static inline void AddKey(BSScrapArray<std::uint32_t>& a_keys, std::uint32_t a_key)
{
    const std::uint32_t index = a_keys.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&a_keys), a_keys.capacity(), sizeof(std::uint32_t));
    a_keys[index] = a_key;
}

// Starts at the triangle of a_start and searches until a triangle of one of the goals is reached.
std::int32_t NavMeshSearchMultipleGoals::BuildNodePath(const BSFastNavmeshTriLocation& a_start, BSScrapArray<BSPathingLocation>& a_goals,
    BSScrapArray<BSFastNavmeshTriLocation>& a_nodes, BSScrapArray<BSFastNavmeshEdgeHandle>& a_links, INavmeshSearchFilterSet& a_filters)
{
    StartNode.pNavMesh = a_start.pNavMesh;
    StartNode.usTriangle = a_start.usTriangle;
    StartNode.Location = StartNode.pNavMesh->GetTriangleCenter(StartNode.usTriangle);
    StartTriangle(StartNode, 0.0f);

    GoalNodeKeys.ReserveMore(a_goals.size());
    bool goalSet = false;
    for (std::uint32_t i = 0; i < a_goals.size(); ++i) {
        a_goals[i].Function11b70b0();
        if (a_goals[i].HasNavMeshData()) {
            BSTSmartPointer<BSNavmesh> navMesh;
            std::uint16_t              triangle = BSNavmesh::kNoTriangle;
            if (a_goals[i].GetNavMeshAndTriangle(navMesh, triangle)) {
                AddKey(GoalNodeKeys, TriangleKey(navMesh.get(), triangle));
                if (!goalSet) {
                    GoalNode.pNavMesh = navMesh.get();
                    GoalNode.usTriangle = triangle;
                    GoalNode.Location = GoalNode.pNavMesh->GetTriangleCenter(GoalNode.usTriangle);
                    goalSet = true;
                }
            } else {
                AddKey(GoalNodeKeys, kNoKey);
            }
        } else {
            AddKey(GoalNodeKeys, kNoKey);
        }
    }

    pFilters = &a_filters;
    const std::int32_t found = Search(a_nodes, a_links, false) ? iFirstGoalNodeFound : kNoGoal;
    pFilters = nullptr;
    return found;
}
