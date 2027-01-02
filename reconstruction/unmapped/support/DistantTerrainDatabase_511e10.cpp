// Source exposure: mixed (merged units; community headers; names of the Fallout 4 sibling decompilation through the included headers; the pinned image listing).
// Code origin: the walk is the merged template of unmapped/support/FreeFunction_4294b0.h with another database and printer; checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x511e10 EntryTable4294b0<DistantTerrainDatabase>::ForEach<DistantTerrainModelPrinter>
// CI hash: 0x511e10 ??$ForEach@UDistantTerrainModelPrinter@@@?$EntryTable4294b0@UDistantTerrainDatabase@@@@QEAAXAEAUDistantTerrainModelPrinter@@@Z
// Adapted bodies: none here; see the header.
#include "DistantTerrainDatabase_511e10.h"

// Lists the models of the distant terrain that have more holders than a threshold: walks the hash table of the terrain
// chunks, an instance of the shared EntryTable4294b0, and hands each finished chunk to the printer.
template void EntryTable4294b0<DistantTerrainDatabase>::ForEach<DistantTerrainModelPrinter>(DistantTerrainModelPrinter&);  // compared: 0x511e10
