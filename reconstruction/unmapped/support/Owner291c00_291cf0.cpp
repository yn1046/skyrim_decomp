// Source exposure: mixed (the pinned image listing; merged units of this project through the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled in the headers
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x291cf0 Owner291c00::Function291cf0
// Adapted bodies: none
#include "Owner291c00_291cf0.h"

// Whether the time kept for a cell of the second grid is over. False outside that grid, and when it is not larger than the grid to load.
bool Owner291c00::Function291cf0(std::int32_t a_x, std::int32_t a_y)
{
    if (g_loadedGridCount207b628 > g_gridsToLoad2079eb0) {
        const std::int32_t distanceX = GridDistance(a_x, g_tes32303b8->currentGridX);
        const std::int32_t distanceY = GridDistance(a_y, g_tes32303b8->currentGridY);
        const std::int32_t reach = static_cast<std::int32_t>(g_loadedGridCount207b628) >> 1;
        if (distanceX <= reach && distanceY <= reach) {
            const std::uint32_t cell = (static_cast<std::uint32_t>(a_x) << 16) | static_cast<std::uint16_t>(a_y);
            BSSpinLockGuard guard(lock);
            const CellTimeMap291c00::Entry* const entry = cellTimes.Find(cell);
            if (entry && g_counterValue3275610 > entry->time) {
                return true;
            }
        }
    }
    return false;
}
