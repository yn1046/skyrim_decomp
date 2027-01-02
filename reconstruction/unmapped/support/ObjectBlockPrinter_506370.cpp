// Source exposure: mixed (community headers; merged units; the pinned image listing).
// Code origin: adapted from the merged units named below, checked against the pinned image.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x506370 EntryTable4294b0<ObjectBlockDatabase>::ForEach<ObjectBlockPrinter>
// CI hash: 0x506370 ??$ForEach@UObjectBlockPrinter@@@?$EntryTable4294b0@UObjectBlockDatabase@@@@QEAAXAEAUObjectBlockPrinter@@@Z
// Adapted bodies: ModelReport::Print, from unmapped/support/FreeFunction_fc9ec0.h; Obj509820::Push, from unmapped/support/Obj509820.cpp. Both are in this unit's header.
#include "ObjectBlockPrinter_506370.h"

// Lists the models of the loaded distant object blocks that have more holders than the report's threshold.
// ObjectBlockTable is EntryTable4294b0<ObjectBlockDatabase>; the loop over its entries is ForEach in FreeFunction_4294b0.h.
template void ObjectBlockTable::ForEach<ObjectBlockPrinter>(ObjectBlockPrinter&);
