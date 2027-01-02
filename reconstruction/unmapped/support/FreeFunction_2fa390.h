// Source exposure: mixed (community headers; compared functions from the pinned image).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Function2fa390, NiPoint3_2fa390, NiMatrix3_2fa390, NiTransform_2fa390, hkVector4_2fa390, hkRotation_2fa390, hkTransform_2fa390, ToHavok_2fa390, kHavokScale_2fa390, a_transform, a_matrix, a_point, a_lane, a_other: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

constexpr float kHavokScale_2fa390 = 0.0142875f;

struct NiPoint3_2fa390
{
    float x;  // 00
    float y;  // 04
    float z;  // 08
};
static_assert(sizeof(NiPoint3_2fa390) == 0xC, "NiPoint3_2fa390 size");

struct NiMatrix3_2fa390
{
    NiPoint3_2fa390 GetCol(int a_col) const
    {
        return { entry[0][a_col], entry[1][a_col], entry[2][a_col] };
    }

    float entry[3][3];  // 00
};
static_assert(sizeof(NiMatrix3_2fa390) == 0x24, "NiMatrix3_2fa390 size");

struct NiTransform_2fa390
{
    NiMatrix3_2fa390 rotate;     // 00
    NiPoint3_2fa390  translate;  // 24
    float            scale;      // 30
};
static_assert(sizeof(NiTransform_2fa390) == 0x34, "NiTransform_2fa390 size");

struct hkVector4_2fa390
{
    hkVector4_2fa390() {}

    hkVector4_2fa390& operator=(const hkVector4_2fa390& a_other)
    {
        quad = a_other.quad;
        return *this;
    }

    float& operator()(int a_lane) { return quad.m128_f32[a_lane]; }

    void Set(float a_x, float a_y, float a_z)
    {
        quad.m128_f32[0] = a_x;
        quad.m128_f32[1] = a_y;
        quad.m128_f32[2] = a_z;
        quad.m128_f32[3] = 0.0f;
    }

    __m128 quad;  // 00
};
static_assert(sizeof(hkVector4_2fa390) == 0x10, "hkVector4_2fa390 size");

inline hkVector4_2fa390 ToHavok_2fa390(const NiPoint3_2fa390& a_point)
{
    hkVector4_2fa390 result;
    result(0) = a_point.x * kHavokScale_2fa390;
    result(1) = a_point.y * kHavokScale_2fa390;
    result(2) = a_point.z * kHavokScale_2fa390;
    result(3) = 0.0f;
    return result;
}

struct hkRotation_2fa390
{
    void Set(const NiMatrix3_2fa390& a_matrix)
    {
        const NiPoint3_2fa390 c0 = a_matrix.GetCol(0);
        col0.Set(c0.x, c0.y, c0.z);
        const NiPoint3_2fa390 c1 = a_matrix.GetCol(1);
        col1.Set(c1.x, c1.y, c1.z);
        const NiPoint3_2fa390 c2 = a_matrix.GetCol(2);
        col2.Set(c2.x, c2.y, c2.z);
    }

    hkVector4_2fa390 col0;  // 00
    hkVector4_2fa390 col1;  // 10
    hkVector4_2fa390 col2;  // 20
};
static_assert(sizeof(hkRotation_2fa390) == 0x30, "hkRotation_2fa390 size");

struct hkTransform_2fa390
{
    hkRotation_2fa390 rotation;     // 00
    hkVector4_2fa390  translation;  // 30
};
static_assert(sizeof(hkTransform_2fa390) == 0x40, "hkTransform_2fa390 size");

hkTransform_2fa390 Function2fa390(const NiTransform_2fa390& a_transform);  // compared: 0x2fa390
