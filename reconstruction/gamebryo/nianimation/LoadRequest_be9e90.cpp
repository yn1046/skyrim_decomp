// Source exposure: mixed (the pinned image listing; existing reconstructed declarations; community headers, run-time type information, CrashLogger PDB names and sibling sources through the included headers).
// Code origin: original reconstruction from the pinned image listing; the append steps are adapted from the merged bscore/BSTArray_301750.h and the request view from the merged AnimationFileManagerSingleton_be77e0.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Adapted bodies: EndArray_be9e90::AddMoved from BSTArray::Add of the merged bscore/BSTArray_301750.h, which has it from fo4-private@1b765c70 src/BSCore/BSTArray.h:332 (author-permission), with an element that is moved instead of copied
// 0xbe9e90 LoadRequest_be9e90::LoadFiles
#include "LoadRequest_be9e90.h"

// Loads the files of the request from the last one to the first and takes each of them off the list, also when it
// did not load. Returns whether the list of loaded files has an entry now.
bool LoadRequest_be9e90::LoadFiles(std::uint32_t a_priority)
{
    AutoMemContext memoryContext(kAnimationMemoryContext);
    FileHandle     entry;
    while (!files.IsEmpty()) {
        const std::uint64_t* const option = unk61 ? &g_unk20c5ce0 : &g_unk326fbb8;
        const std::int32_t         result = Functionbc5230(files.Last(), entry, false, a_priority, option);
        if (result == kBusy || result == kNone) {
            loaded.AddMoved(static_cast<FileHandle&&>(entry));
        }
        files.RemoveLast();
    }
    return loaded.size() > 0;
}
