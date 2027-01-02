// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing; sibling sources (fo4-private) through the merged bscore/BSTArray_ce0a20.h).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the header
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: LicenseRef-Author-Permission
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2.json
// Adapted bodies: BSTArray::Add after BSTArray::AddUnchecked and the destructor of BSTArrayAllocatorFunctor from the merged bscore/BSTArray_ce0a20.h (fo4-private@1b765c70 src/BSCore/BSTArray.h:332, author-permission); BSTArray::Clear after the clear of skyrim/interface/FreeFunction_90c750.h; BSTArray::~BSTArray as in the merged bscore/BSTArray.h (after CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/B/BSTArray.h:427, MIT).
// AddUninitialized: SIBLING(fo4-private@1b765c70, author-permission); as in the merged bscore/BSTArray_ce0a20.h
// Sibling source: fo4-private@1b765c70 src/BSCore/BSTArray.h:332
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1403cae20.cpp:125 resembles BSTArray::~BSTArray (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_141dc0000_5_f4_mbstarray.cpp:29 resembles BSTArray::Add (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142810000_0_o2.cpp:351 resembles BSTArray::Clear (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// 0x37ff20 ConsoleFunctions::BuildBNetModArchive
// CI hash: 0x37ff20 ?BuildBNetModArchive@ConsoleFunctions@@SA_NPEBUSCRIPT_PARAMETER@@PEAVScriptData@@PEAVTESObjectREFR@@2PEAVScript@@PEAVScriptLocals@@AEANAEAI@Z
#include "ConsoleFunctions_37ff20.h"

// Reads an archive name and up to three file names, and writes the list of those files into the archive file.
bool ConsoleFunctions::BuildBNetModArchive(const SCRIPT_PARAMETER* a_paramInfo, ScriptData* a_scriptData, TESObjectREFR* a_thisObj,
                                           TESObjectREFR* a_containingObj, Script* a_scriptObj, ScriptLocals* a_locals, double&,
                                           std::uint32_t& a_opcodeOffsetPtr)
{
    char thirdFile[0x200];
    char secondFile[0x200];
    char firstFile[0x200];
    char archiveName[0x200];
    thirdFile[0] = 0;
    secondFile[0] = 0;
    firstFile[0] = 0;
    archiveName[0] = 0;
    if (a_paramInfo && !Script::ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffsetPtr, a_thisObj, a_containingObj,
                                                a_scriptObj, a_locals, archiveName, firstFile, secondFile, thirdFile)) {
        return false;
    }
    BSTArray<Functionec2170> files;
    if (firstFile[0]) {
        files.Add(Functionec2170(BSFixedString(firstFile)));
    }
    if (secondFile[0]) {
        files.Add(Functionec2170(BSFixedString(secondFile)));
    }
    if (thirdFile[0]) {
        files.Add(Functionec2170(BSFixedString(thirdFile)));
    }
    char path[0x200];
    FormatString(path, sizeof(path), g_format18432c4, archiveName);
    BSSystemFileStorage file(path, 2, 2);
    if (file.IsGood()) {
        Functionec2310(file, files);
    }
    return true;
}
