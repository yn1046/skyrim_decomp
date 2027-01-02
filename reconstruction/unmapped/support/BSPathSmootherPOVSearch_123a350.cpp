// Source exposure: mixed (the pinned image listing; CrashLogger PDB names and community declarations; sibling bodies through the merged bscore/BSTArray_3c39c0.h, the sibling momusdigital/f4_decomp and fo4-private among them).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// 0x123a350 BSPathSmootherPOVSearch::Function123a350
// CI hash: 0x123a350 ?Function123a350@BSPathSmootherPOVSearch@@QEAAXXZ
// Adapted bodies: BSTArray::GetItemIndex, Add, DestructItems and Clear, which the unit runs through the merged bscore/BSTArray_3c39c0.h.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:48 BSTArray::GetItemIndex (CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp:37 BSTArray::Add (CC0-1.0)
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332 BSTArray::Add (author-permission)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_140148c40.cpp:136 BSTArray::DestructItems, BSTArray::Clear (CC0-1.0)
// BSTArray::GetItemIndex, BSTArray::DestructItems, BSTArray::Clear: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); bodies run through the merged bscore/BSTArray_3c39c0.h
// BSTArray::Add: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0) SIBLING(fo4-private@1b765c70, author-permission); through the same header
#include "BSPathSmootherPOVSearch_123a350.h"

// Collects the points near each mesh of the way, once for each mesh, and appends a point of the search for each of them.
void BSPathSmootherPOVSearch::Function123a350()
{
    if (!g_marker3250778) {
        return;
    }

    BSScrapArray<PathPoint123a350> points(0x20);
    BSScrapArray<BSNavmesh*>       visited(0x20);
    for (std::uint32_t i = 0; i < corridor->QSize(); ++i) {
        BSNavmesh* const mesh = (*corridor)[i].navmesh;
        if (i == 0 || mesh != visited.QBuffer()[visited.QSize() - 1]) {
            if (visited.GetItemIndex(mesh) == BSTArrayBase::kNotFound) {
                points.Clear(false);
                if (const void* const info = mesh->Function11deea0()) {
                    g_marker3250778->GatherPoints(info, points);
                    for (std::uint32_t j = 0; j < points.QSize(); ++j) {
                        const PathPoint123a350& point = points[j];
                        PathSmootherEnd* const end = new PathSmootherEnd();
                        // NOTE: original does not test the result of the new expression.
                        end->state = 4;
                        end->position = point.position;
                        end->distance = agent->radius + point.offset + kDistanceMargin;
                        arrays[2].Add(end);
                    }
                }
            }
            visited.Add(mesh);
        }
    }
}
