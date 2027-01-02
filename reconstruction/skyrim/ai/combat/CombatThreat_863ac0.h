// Source exposure: mixed (pinned image listing, CrashLogger PDB names and shared headers with community declarations and sibling credits).
// Code origin: reconstruction from the pinned listing with the shape declarations and small constructors based on the merged units credited below.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14080ec30.cpp:343 resembles Scale (found by check_origin, not opened or used, CC0-1.0)
// Community source: CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiPoint3.cpp (MIT), via NiPoint3_2dfa60.h
// Adapted bodies: Line863ac0 and Sphere863ac0 constructors follow skyrim/ai/combat/CombatAreaRadius_80e900.h (MIT). Scale follows NiPoint3::operator* in gamebryo/nimain/NiPoint3_2dfa60.h (MIT) with the scalar first.
// CombatThreat, PredictPath: STANDIN CRASHLOGGER_PDB(59818@2026.10.24); partial class, with the two arguments and bool result used in ThreatTable_8655b0.h
// DeleteThis: as in ThreatTable_8655b0.h, labelled there
// NiPoint3, NiMatrix3, BuildFromAnglesZYX, SqrLength: from NiTransform_3508d0.h and its includes, labelled there
// AnyShape, Line863ac0, Capsule863ac0, Cone863ac0, Sphere863ac0, Moving863ac0: GUESS(low) STANDIN; shape layouts as in skyrim/ai/SweptShape_56b580.h
// kind: GUESS(low); as in ThreatTable_8655b0.h
// capsule, cone, movingSphere, movingCapsule, movingCone: GUESS(low)
// location, angle, reach, spread, cachedLinearVelocity: GUESS(low); as in skyrim/ai/combat/CombatThreat_863f50.h
// a_start, a_vector, a_radius, a_end, a_shape, a_move, a_factor, a_point, Scale, Tag, a_time, a_path, type, line, start, vector, length2, radius, end, shape, move, center, Set, Store, rotation, direction, kConeSpread: GUESS(low)
// g_forward20ced58, g_sphere32049a0, g_capsule32049a4, g_movingSphere32049a8, g_cone32049ac, g_movingCone32049b0, g_movingCapsule32049b4: GUESS(low)
#pragma once
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include "gamebryo/nimain/NiTransform_3508d0.h"

extern const NiPoint3 g_forward20ced58;  // data at 0x20ced58
extern unsigned g_sphere32049a0;         // data at 0x32049a0
extern unsigned g_capsule32049a4;        // data at 0x32049a4
extern unsigned g_movingSphere32049a8;   // data at 0x32049a8
extern unsigned g_cone32049ac;           // data at 0x32049ac
extern unsigned g_movingCone32049b0;     // data at 0x32049b0
extern unsigned g_movingCapsule32049b4;  // data at 0x32049b4

struct Line863ac0
{
    // Keep the segment's squared length with its vector.
    Line863ac0(const NiPoint3& a_start, const NiPoint3& a_vector) { Set(a_start, a_vector); }
    void Set(const NiPoint3&, const NiPoint3&);  // 0x5654d0
    NiPoint3 start;
    NiPoint3 vector;
    float length2;
};

struct Capsule863ac0
{
    // Uniform width along the segment.
    Capsule863ac0(const NiPoint3& a_start, const NiPoint3& a_vector, float a_radius) :
        type(g_capsule32049a4), line(a_start, a_vector), radius(a_radius) {}
    unsigned type;
    Line863ac0 line;
    float radius;
};

struct Cone863ac0
{
    // The radius grows with distance from the origin.
    Cone863ac0(const NiPoint3& a_start, const NiPoint3& a_vector, float a_radius, float a_end) :
        type(g_cone32049ac), line(a_start, a_vector), radius(a_radius), end(a_end) {}
    unsigned type;
    Line863ac0 line;
    float radius;
    float end;
};

struct Sphere863ac0
{
    // A round threat with no facing direction.
    Sphere863ac0(const NiPoint3& a_start, float a_radius) :
        type(g_sphere32049a0), center(a_start), radius(a_radius) {}
    unsigned type;
    NiPoint3 center;
    float radius;
};

template<class T, unsigned& Tag>
struct Moving863ac0
{
    // Add a translation to the shape at its current position.
    Moving863ac0(const T& a_shape, const NiPoint3& a_move) :
        type(Tag), shape(a_shape), move(a_move) {}
    // Build a swept sphere from its center and radius.
    Moving863ac0(const NiPoint3& a_start, float a_radius, const NiPoint3& a_move) :
        type(Tag), shape(a_start, a_radius), move(a_move) {}
    unsigned type;
    T shape;
    NiPoint3 move;
};

// ThreatTable_8655b0.h supplies a 56-byte destination and reads its leading shape tag.
// These are the five alternatives written by PredictPath. Each starts with the tag.
struct AnyShape
{
    union
    {
        std::uint8_t kind = 0xFF;
        Capsule863ac0 capsule;
        Cone863ac0 cone;
        Moving863ac0<Sphere863ac0, g_movingSphere32049a8> movingSphere;
        Moving863ac0<Capsule863ac0, g_movingCapsule32049b4> movingCapsule;
        Moving863ac0<Cone863ac0, g_movingCone32049b0> movingCone;
    };
};
static_assert(sizeof(AnyShape) == 0x38, "AnyShape size");

// Copy only the selected shape into the caller's path storage.
template<class T>
static inline void Store(AnyShape* a_path, const T& a_shape)
{
    static_assert(sizeof(T) <= sizeof(AnyShape), "shape storage");
    memcpy_s(a_path, sizeof(AnyShape), &a_shape, sizeof(T));
}

// Scale the displacement along each axis.
static inline NiPoint3 Scale(float a_factor, const NiPoint3& a_point)
{
    return NiPoint3(a_factor * a_point.x, a_factor * a_point.y, a_factor * a_point.z);
}

// The shape declarations use separate views because SweptShape_56b580.h lacks the constructors and ThreatTable_8655b0.h lacks the fields.
// The PDB has a placeholder void prototype. The call in ThreatTable_8655b0.h passes the time and shape storage and tests the result.
// This view adds the motion fields missing in ThreatTable_8655b0.h.
class CombatThreat
{
public:
    virtual ~CombatThreat();    // 00
    virtual void DeleteThis();  // 01

    bool PredictPath(float a_time, AnyShape* a_path);  // compared: 0x863ac0

    std::uint8_t unk08[0x10];
    NiPoint3 location;
    NiPoint3 angle;
    float radius;
    float unk34;
    float reach;
    float spread;
    std::uint8_t unk40[0x18];
    NiPoint3 cachedLinearVelocity;
    float unk64;
};
static_assert(sizeof(CombatThreat) == 0x68, "CombatThreat size");
static_assert(offsetof(CombatThreat, cachedLinearVelocity) == 0x58, "CombatThreat velocity");
static_assert(sizeof(Moving863ac0<Sphere863ac0, g_movingSphere32049a8>) == 0x24, "swept sphere");
static_assert(sizeof(Moving863ac0<Capsule863ac0, g_movingCapsule32049b4>) == 0x34, "swept capsule");
static_assert(sizeof(Moving863ac0<Cone863ac0, g_movingCone32049b0>) == sizeof(AnyShape), "swept cone");
