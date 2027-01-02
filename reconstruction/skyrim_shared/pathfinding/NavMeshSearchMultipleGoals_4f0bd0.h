// Source exposure: mixed (the pinned image listing and its run-time type information; the public sibling decompilation, through merged units; community declarations and CrashLogger PDB names through the included headers).
// Code origin: reconstructed from the pinned image listing with adapted bodies as listed under Adapted bodies.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations through Pathing_4d7ac0.h; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140770000_e_o2.cpp:1125 (the default arm of the switch over the answer of the node map; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140780000_3_o2.cpp:1236 (node creation, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1424f0000_d_o2.cpp:1061 (AddNode, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142510000_a_f2.cpp:129 (AddStartNode and BSFastNavmeshTriLocation::Key, by way of the merged BSNavmeshSearch_11ff790.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140010000_c_o2.cpp:268 (GetCenter, by way of the merged BSNavmeshRaycast.h and Pathing_4d7ac0.h; the file itself was not opened; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140780000_c_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3ops.cpp:263 resembles NavMeshSearchMultipleGoals::BuildNodePath (found by the origin check and read after the match; names and the type of the start were taken from it, no body was adapted from it; CC0-1.0)
// Adapted bodies: StartNodeFor and StartTriangle follow AddNode and AddStartNode of the merged BSNavmeshSearch_11ff790.h, as in the merged NavMeshSearchHide_4eded0.h; Search, Key and CopyConstructNodeHelper run from BSNavmeshSearch_11ff790.h, GetTriangleCenter and the NiPoint3 members from Pathing_4d7ac0.h and the containers from bscore/BSScrapArray.h, each credited there (CC0-1.0)
// NavMeshSearchMultipleGoals: EXE_RTTI; the whole members in place of the partial views in NavMeshSearchMultipleGoals_4f0b60.h and NavMeshSearchMultipleGoals_4f0b00.h
// NavMeshSearchMultipleGoals::BuildNodePath: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// GoalNodeKeys, iFirstGoalNodeFound: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// GetOrCreateAStarNode: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged BSNavmeshSearch_11ff790.h
// StartNodeFor, StartTriangle: GUESS(low); as in the merged NavMeshSearchHide_4eded0.h
// Copy, key, node, copy, created: GUESS(low)
// a_start, a_goals, a_nodes, a_links, a_filters, a_key, a_cost, a_copy, a_node, a_first, a_heuristic: GUESS(low)
// BSNavmeshSearch, BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, CopyConstructNodeHelper and the other search names: from BSNavmeshSearch_11ff790.h, labelled there
#pragma once

#include "BSNavmeshSearch_11ff790.h"

// A search from one triangle towards the nearest of several places.
class NavMeshSearchMultipleGoals : public BSNavmeshSearch
{
public:
    using Copy = CopyConstructNodeHelper<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>;

    // Returns the index of the goal the search reached, or -1.
    std::int32_t BuildNodePath(const BSFastNavmeshTriLocation& a_start, BSScrapArray<BSPathingLocation>& a_goals, BSScrapArray<BSFastNavmeshTriLocation>& a_nodes,
        BSScrapArray<BSFastNavmeshEdgeHandle>& a_links, INavmeshSearchFilterSet& a_filters);  // compared: 0x4f0bd0

    // The node map receives the packed triangle index as a wide key, as in the merged NavMeshSearchHide_4eded0.h.
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(std::uint64_t a_key, float a_cost, const Copy& a_copy, Node*& a_node);  // callee at 0x4ee3e0

    // Add a new queue entry, or use the cheaper path to an existing one.
    Node* StartNodeFor(const BSFastNavmeshTriLocation& a_first, float a_heuristic)
    {
        const std::uint64_t key = a_first.Key();
        Node*               node = nullptr;
        const Copy          copy(NodeHeap, a_first);
        switch (GetOrCreateAStarNode(key, 0.0f, copy, node)) {
        case ASTAR_CREATED_NEW_NODE: {
            Node* const created = node;
            created->fHeuristic = a_heuristic;
            SearchQueue.AddNode(created);
            return created;
        }
        case ASTAR_MUST_SET_LINKDATA:
            break;
        case ASTAR_OLD_COST_IS_BETTER:
            node = nullptr;
            break;
        default:
            // NOTE: the three answers that the enumeration names have their arms above, so none of them comes here. The original keeps
            // this separate defensive arm all the same, as in the merged NavMeshSearchFitSphere_4eaa20.h, BSPrecomputedNavmeshInfoSearch_11c9810.h
            // and BSPrecomputedNavmeshInfoSearch_11c9980.h and in the cited Fallout 4 sibling switch; without it, or joined to the arm above, the function does not match.
            node = nullptr;
            break;
        }
        return node;
    }

    // Remember the first start triangle in the search.
    void StartTriangle(const BSFastNavmeshTriLocation& a_first, float a_heuristic)
    {
        Node* const node = StartNodeFor(a_first, a_heuristic);
        if (!pStartAStarNode) {
            pStartAStarNode = node;
        }
    }

    BSScrapArray<std::uint32_t> GoalNodeKeys;         // 1B0
    std::int32_t                iFirstGoalNodeFound;  // 1D0
};
static_assert(sizeof(NavMeshSearchMultipleGoals) == 0x1D8, "NavMeshSearchMultipleGoals size");
