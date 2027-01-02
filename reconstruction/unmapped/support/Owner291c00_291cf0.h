// Source exposure: mixed (the pinned image listing; merged units of this project through the included headers).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// Owner291c00, CellTimeMap291c00, g_counterValue3275610: declared and labelled in Owner291c00.h
// TES, currentGridX, currentGridY, g_tes32303b8, g_gridsToLoad2079eb0: declared and labelled in bsmain/TES_1a2520.h
// g_loadedGridCount207b628: GUESS(low); the name of the merged Owner291e70.h
// GridDistance, a_first, a_second: GUESS(low)
#pragma once

#include <cstdint>
#include <cstdlib>

#include "bsmain/TES_1a2520.h"
#include "bscore/BSSpinLockGuard_199fa0.h"
#include "Owner291c00.h"

extern std::uint32_t g_loadedGridCount207b628;  // data at 0x207b628, guess: the width of a second grid

// How many cells lie between two places on one axis of the grid.
inline std::int32_t GridDistance(std::int32_t a_first, std::int32_t a_second)
{
    return std::abs(a_first - a_second);
}
