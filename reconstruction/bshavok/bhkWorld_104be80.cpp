// Source exposure: mixed (pinned image listing, CrashLogger layouts and the project headers with community and sibling declarations).
// Code origin: original reconstruction with the world lock adapted from bhkWorld_104ac30.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x104be80 bhkWorld::PickObject
// Adapted bodies: none in this file. The world lock adaptation is credited in the header.
// CI hash: 0x104be80 ?PickObject@bhkWorld@@UEAA_NAEAUbhkPickData@@@Z
#include "bhkWorld_104be80.h"

// Use a supplied broad phase cache when available.
static __forceinline void Cast(hkpWorld* world, bhkPickData& data, hkpRayHitCollector& collector)
{
    if (data.aabbCache) {
        hkpWorldRayCaster caster;
        caster.sub_140B28060(world->broadPhase, data.rayInput, world->collisionFilter, data.aabbCache, collector);
    } else {
        world->castRay(data.rayInput, collector);
    }
}

// Cast a picking ray and retain the nearest hit from the selected collector.
bool bhkWorld::PickObject(bhkPickData& data)
{
    // The failed flag is only set for the time limit. A missing world leaves the output untouched.
    if (!g_pickEnabled && g_stepTime3336520 > (g_useAlt ? g_altLimit : g_limit)) {
        data.pickFailed = true;
        data.rayOutput.Reset();
        return false;
    }
    hkTimerCommandAdd(g_pickTimer);
    bool hit = false;
    if (auto world = GetWorld1()) {
        Guard104be80 guard(*this, WorldLockMode::kRead);
        auto& input = data.rayInput;
        constexpr int kXYZ = 7;
        constexpr int kMagnitude = 0x7FFFFFFF;
        // A pick supplies a displacement or an explicit end point.
        const auto ray = _mm_loadu_ps(data.ray.quad);
        // Compare magnitudes by clearing each float's sign bit.
        const auto diff = _mm_and_ps(_mm_sub_ps(ray, g_zeroRay), _mm_castsi128_ps(_mm_set1_epi32(kMagnitude)));
        // Only the three spatial coordinates affect this test.
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_epsilon)) & kXYZ) != kXYZ) {
            // Translate the start point by the full vector.
            _mm_storeu_ps(input.to.quad, _mm_add_ps(_mm_loadu_ps(input.from.quad), ray));
        }
        data.rayOutput.Reset();
        auto all = data.allRayHitCollector;
        auto temp = data.allRayHitTempCollector;
        if (all || temp) {
            Cast(world, data, all ? static_cast<hkpRayHitCollector&>(*all) : *temp);
            if (all) {
                if (all->hits._size) {
                    all->Sort();
                    data.rayOutput.CopyHit(all->hits._data[0]);
                    hit = true;
                }
            } else if (temp->hits._size) {
                temp->Sort();
                data.rayOutput.CopyHit(temp->hits._data[0]);
                hit = true;
            }
        } else if (auto closest = data.closestRayHitCollector) {
            closest->rayHit.Reset();
            closest->earlyOutHitFraction = 1.0f;
            Cast(world, data, *closest);
            if (closest->rayHit.rootCollidable) {
                data.rayOutput.CopyHit(closest->rayHit);
                hit = true;
            }
        } else {
            world->CastRay(data.rayInput, data.rayOutput);
            hit = data.rayOutput.rootCollidable != nullptr;
        }
    }
    hkTimerCommandAdd(g_timerEnd);
    return hit;
}
