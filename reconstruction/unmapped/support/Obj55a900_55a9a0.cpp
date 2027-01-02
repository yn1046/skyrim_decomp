// Source exposure: mixed (the pinned image listing; through the included headers, community declarations, the 2013 map names, CrashLogger names, the image's type information and the Fallout 4, Fallout 3 and New Vegas sibling sources).
// Code origin: original reconstruction from the pinned image listing, with the declarations of the included merged headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x55a9a0 Obj55a900::~Obj55a900
// Adapted bodies: none
#include "Obj55a900_55a9a0.h"

// Gives back the entries of every group and the groups of every block; the members then release what they hold.
Obj55a900::~Obj55a900()
{
    Block_55b7c0 block;
    for (BlockMap55a9a0::iterator it = blocks.begin(); it != blocks.end(); ++it) {
        blocks.GetAt(it, block);
        for (std::uint32_t i = 0; i < block.count; ++i) {
            FreeMemory(block.data[i].items);
        }
        FreeMemory(block.data);
    }
}
