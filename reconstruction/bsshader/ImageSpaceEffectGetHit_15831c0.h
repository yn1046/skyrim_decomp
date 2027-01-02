// Source exposure: binary-analysis (pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// ImageSpaceEffectGetHit: EXE_RTTI
// GetHitState_15831c0, unk00, strength12c, effectParams, Function15831c0, g_getHitState, g_time, g_param0, g_param1, g_param2: GUESS(low) STANDIN
// ShaderParam152b170: from reconstruction/unmapped/support/ShaderParam152b170.h, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "../unmapped/support/ShaderParam152b170.h"

struct GetHitState_15831c0
{
    std::uint8_t unk00[0x12c];  // 00
    float        strength12c;   // 12C
};
static_assert(offsetof(GetHitState_15831c0, strength12c) == 0x12c, "GetHitState_15831c0::strength12c offset");

extern GetHitState_15831c0* g_getHitState;   // 0x33d40a0
extern float                g_time;          // 0x20d68d0
extern float                g_param0;        // 0x3698f0c
extern float                g_param1;        // 0x3698f00
extern float                g_param2;        // 0x3698f10

class ImageSpaceEffectGetHit
{
public:
    bool Function15831c0();  // compared: 0x15831c0

    std::uint8_t         unk00[0x30];   // 00
    ShaderParam152b170** effectParams;  // 30
};
static_assert(offsetof(ImageSpaceEffectGetHit, effectParams) == 0x30, "ImageSpaceEffectGetHit::effectParams offset");
