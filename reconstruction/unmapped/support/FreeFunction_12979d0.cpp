// Source exposure: mixed (the pinned image listing; through the included FreeFunction_1297da0.h and FixedVector_1404890.h, labelled there: community headers, CrashLogger PDB names and the public Fallout 4 sibling decompilation).
// Code origin: original reconstruction from the pinned image listing; the shared types come from the merged unit 0x1297da0 and from FixedVector_1404890.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x12979d0 Function12979d0
// CI hash: 0x12979d0 ?Function12979d0@@YAXAEBURequest_1297da0@@AEAUContent_12979d0@@@Z
// Adapted bodies: the compared body, with the steps of the merged twin 0x1297da0 (unmapped/support/FreeFunction_1297da0.cpp) of this project
#include "FreeFunction_12979d0.h"

// Fills in the content for the online service from a request: the two texts and the kind, and adds the platforms of every mode asked for.
void Function12979d0(const Request_1297da0& a_request, Content_12979d0& a_content)
{
    a_content.name = a_request.name ? a_request.name : g_empty_1297da0;
    a_content.description = a_request.description ? a_request.description : g_empty_1297da0;

    for (auto mode = a_request.modes.Begin(); mode != a_request.modes.End(); ++mode) {
        ModePlatforms_1297da0 modePlatforms;
        GetPlatforms_1297da0(*mode, &modePlatforms);
        for (auto platform = modePlatforms.Begin(); platform != modePlatforms.End(); ++platform) {
            a_content.platforms.push_back(*platform);
        }
    }
    a_content.kind = a_request.kind;
}
