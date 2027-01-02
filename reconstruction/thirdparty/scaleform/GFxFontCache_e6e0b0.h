// Source exposure: mixed (community headers and CrashLogger PDB names through the included header; merged units; the pinned image listing).
// Code origin: original; the class and its destructor come from the merged thirdparty/scaleform/GFxFontCacheManager_e6dce0.h, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// GFxFontCache::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24); the compiler's deleting form of GFxFontCache::~GFxFontCache
// DeleteFontCache, a_cache: GUESS(low)
#pragma once

#include "GFxFontCacheManager_e6dce0.h"

// Destroys a font cache with everything it still holds and gives its memory back to the global heap. Null is allowed.
void DeleteFontCache(GFxFontCache* a_cache);
