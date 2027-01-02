// Source exposure: mixed (the pinned image listing; through the included headers: community headers, run-time type information, CrashLogger PDB names, 2013 map names and the sibling decompilations named there).
// Code origin: original, from the pinned image listing; the lock guard constructor as the header says.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xbd9ad0 Objbd9ad0::AddGraph
// CI hash: 0xbd9ad0 ?AddGraph@Objbd9ad0@@QEAAXPEAVBShkbAnimationGraph@@@Z
// Adapted bodies: BSSpinLockGuard::BSSpinLockGuard, as the header says.
#include "Objbd9ad0.h"

// Adds a graph that the list in use does not hold yet. The overflow array is in use while the list in place is full.
void Objbd9ad0::AddGraph(BShkbAnimationGraph* a_graph)
{
    BSWriteLockGuard                     writeGuard(lock);
    BSTSmartPointer<BShkbAnimationGraph> graph(a_graph);
    BSSpinLockGuard                      spinGuard(graphLock);
    if (!graphs.IsFull()) {
        if (!graphs.Contains(graph, graphs.count)) {
            graphs.items[graphs.count++] = graph;
        }
    } else {
        overflow.AddUnique(graph);
    }
}
