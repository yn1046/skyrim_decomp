// Source exposure: mixed (community headers and CrashLogger PDB names through the included header; merged units; the pinned image listing).
// Code origin: original; the class and its destructor come from the merged thirdparty/scaleform/GFxFontCacheManager_e6dce0.h, checked against the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
// 0xe6e0b0 GFxFontCache::dtor_deleting
// CI hash: 0xe6e0b0 ??_GGFxFontCache@@QEAAPEAXI@Z
// Emission helper, not compared: DeleteFontCache; the compiler writes the compared deleting destructor for its delete expression.
// Adapted bodies: none
#include "GFxFontCache_e6e0b0.h"

// Destroys a font cache with everything it still holds and gives its memory back to the global heap. Null is allowed.
void DeleteFontCache(GFxFontCache* a_cache)
{
    delete a_cache;
}
