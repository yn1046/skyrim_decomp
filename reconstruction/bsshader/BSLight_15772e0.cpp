// Source exposure: mixed (the pinned image listing; community headers and CrashLogger PDB names through the included header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x15772e0 ReleasePortalGraph
// Adapted bodies: none
#include "BSLight_15772e0.h"

// Takes the light out of the light lists of its rooms and of the shared nodes of its portals.
void ReleasePortalGraph(BSLight* a_light)
{
    if (a_light->portalGraph && a_light->portalGraph->rooms.iSize > 0) {
        for (std::uint32_t i = 0; i < a_light->rooms.iSize; ++i) {
            BSMultiBoundRoom* room = a_light->rooms[i];
            if (room && room->lights.iSize) {
                BSTArray<BSLight*>& lights = room->lights;
                const std::uint32_t index = FindArrayIndex(lights, a_light);
                if (index != kNoIndex) {
                    RemoveLights(lights, index, 1);
                }
            }
        }
        for (std::uint32_t i = 0; i < a_light->portals.iSize; ++i) {
            BSPortal* portal = a_light->portals[i];
            if (portal) {
                BSPortalSharedNode* node = portal->portalSharedNode;
                if (node && node->lights.iSize) {
                    BSTArray<BSLight*>& lights = node->lights;
                    const std::uint32_t index = FindArrayIndex(lights, a_light);
                    if (index != kNoIndex) {
                        RemoveInOrder(node->lights, lights.data(), lights.iSize, index, 1);
                    }
                }
            }
        }
    }
}
