// Source exposure: binary-analysis (pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled in ImageSpaceEffectGetHit_15831c0.h
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x15831c0 ImageSpaceEffectGetHit::Function15831c0
// Adapted bodies: none
#include "ImageSpaceEffectGetHit_15831c0.h"

#include <cmath>

// Updates the hit-effect shader parameters from the current hit strength and elapsed time.
bool ImageSpaceEffectGetHit::Function15831c0()
{
    ShaderParam152b170* const param = effectParams[3];
    const float               time = g_time;
    const float               strength = g_getHitState->strength12c;
    const float               p0 = g_param0;
    param->Function152b170(0, 1.0f, 0.0f, g_param1 * p0, p0);
    const float angle = time * 0.0017453278f;
    param->Function152b170(1, std::sinf(angle) * strength, std::cosf(angle) * strength, 1.0f, 1.0f);
    g_param2 = 2.0f;
    return true;
}
