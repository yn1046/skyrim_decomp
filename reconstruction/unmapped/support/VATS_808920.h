// Source exposure: mixed (CrashLogger PDB names; community declarations; existing reconstructed declarations; the pinned image listing; sibling resemblances reported by the origin check).
// Code origin: original reconstruction from the pinned image listing; the test of the command is adapted from the merged unit unmapped/support/Owner808850.cpp.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Adapted bodies: VATS::Function808850 from the merged unit unmapped/support/Owner808850.cpp, which compares it as a member of a stand-in owner
// Community source: powerof3/CommonLibSSE@654e55f src/RE/N/NiPoint3.cpp:147 resembles operator- (found by the origin check after the unit was written; not opened; GPL-3.0; nothing was adapted from it)
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/gamebryo2.2/corelibs/nicollision/nicapsulebv.cpp:145 resembles operator- (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/bsshader/particleshaderproperty.cpp:956 resembles operator- (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_1402040e0.cpp:295 resembles operator- (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140580000_f_f2_mnipoint3.cpp:125 resembles Length (found by the origin check after drafting; not opened; nothing was adapted from it; CC0-1.0)
// VATS, VATSCommand, commandList, mode, cameraShotQueue, cameraShot, safetyTime, cameraTime, castingAfterKillDelay, killProjectile, killProjectile2, VATS::unk58, attacker, VATS::AdvanceCameraShot: STANDIN CRASHLOGGER_PDB(59818@2026.10.24); partial views, declared again because the view in VATS_8066d0.h needs array and hit data headers that do not go with the actor header included here
// actionPoints, unk04, targetHandle, BGSCameraShot, BGSCameraShot::cameraAction, CAM_ACTION, kShoot, kFly, kHit, kDraw, kSwing: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the action stands in the shot data there, and unk04 is the first of several small members; the shot is declared again because the merged skyrim/camera/BGSCameraShot_319330.h has the action as a plain number
// Setting: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// settingValue, settingName, GetInteger: GUESS(low)
// VATSCommandList, commands, capacity, unk0C, count, unk14, VATS::unk00, BGSCameraShot::unk00: GUESS(low) STANDIN; the array of the commands spelled out, declared again because the one in VATS_808210.h holds commands without their target
// VATS::Function808920, VATS::Function808850, a_command, kLastProjectileFreeAction, g_cameraAction3252a58, g_hitRangeSetting20a5538, Length, a_vector, a_left, a_right, operator-: GUESS(low)
// command, target, advanced, difference, range, distance, secondDifference, secondRange, secondDistance: GUESS(low)
// TESObjectREFR, TESObjectREFR::GetBoundMax, TESObjectREFR::IsDead, Actor, ActorState, ATTACK_STATE_ENUM, GetAttackState, NiPoint3: from bsscript/Actor_6c5220.h, labelled there
// HandleManager17ebe0, BSPointerHandleSmartPointer, BSPointerHandle: from skyrim_shared/refs/BSPointerHandleLookup.h, labelled there
#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>

#include "../../bsscript/Actor_6c5220.h"

// What a camera shot shows; the kill camera goes through the actions in this order.
enum CAM_ACTION : std::int32_t
{
    kShoot = 0,
    kFly = 1,
    kHit = 2
};

// The attack states of a melee attacker that is not through with the blow yet.
constexpr ATTACK_STATE_ENUM kDraw = static_cast<ATTACK_STATE_ENUM>(1);
constexpr ATTACK_STATE_ENUM kSwing = static_cast<ATTACK_STATE_ENUM>(2);

class BGSCameraShot
{
public:
    std::uint8_t unk00[0x58];   // 00
    CAM_ACTION   cameraAction;  // 58
};
static_assert(offsetof(BGSCameraShot, cameraAction) == 0x58, "BGSCameraShot::cameraAction offset");

// One queued action.
class VATSCommand
{
public:
    std::uint32_t                  actionPoints;  // 00
    std::uint8_t                   unk04[8];      // 04
    BSPointerHandle<TESObjectREFR> targetHandle;  // 0C
};
static_assert(offsetof(VATSCommand, targetHandle) == 0x0C, "VATSCommand::targetHandle offset");

// The last of the actions that do not send a projectile to the target.
constexpr std::uint32_t kLastProjectileFreeAction = 2;

// The queued commands.
struct VATSCommandList
{
    VATSCommand** commands;  // 00
    std::uint32_t capacity;  // 08
    std::uint32_t unk0C;     // 0C
    std::uint32_t count;     // 10
    std::uint32_t unk14;     // 14
};
static_assert(sizeof(VATSCommandList) == 0x18, "VATSCommandList size");

class VATS
{
public:
    void Function808920(const VATSCommand* a_command);  // compared: 0x808920
    bool AdvanceCameraShot();                           // callee at 0x8091c0

    // Tells whether the command, or else the first one of the list, needs no projectile. The image also has this
    // body on its own, at 0x808850.
    bool Function808850(const VATSCommand* a_command) const
    {
        const VATSCommand* command = a_command;
        if (!command) {
            command = commandList.count > 0 ? commandList.commands[0] : nullptr;
        }
        return command && command->actionPoints <= kLastProjectileFreeAction;
    }

    std::uint64_t   unk00;                  // 00
    VATSCommandList commandList;            // 08
    std::uint32_t   mode;                   // 20
    void*           cameraShotQueue;        // 28
    BGSCameraShot*  cameraShot;             // 30
    float           safetyTime;             // 38
    float           cameraTime;             // 3C
    float           castingAfterKillDelay;  // 40
    TESObjectREFR*  killProjectile;         // 48
    TESObjectREFR*  killProjectile2;        // 50
    std::uint8_t    unk58[0x50];            // 58
    Actor*          attacker;               // A8
};
static_assert(offsetof(VATS, commandList) == 0x08, "VATS::commandList offset");
static_assert(offsetof(VATS, cameraShot) == 0x30, "VATS::cameraShot offset");
static_assert(offsetof(VATS, cameraTime) == 0x3C, "VATS::cameraTime offset");
static_assert(offsetof(VATS, killProjectile) == 0x48, "VATS::killProjectile offset");
static_assert(offsetof(VATS, killProjectile2) == 0x50, "VATS::killProjectile2 offset");
static_assert(offsetof(VATS, attacker) == 0xA8, "VATS::attacker offset");

// A game setting that holds a whole number.
class Setting
{
public:
    virtual ~Setting();  // 00

    // The value as a whole number.
    std::int32_t GetInteger() const { return settingValue; }

    std::int32_t settingValue;  // 08
    const char*  settingName;   // 10
};
static_assert(sizeof(Setting) == 0x18, "Setting size");

// The way from the right point to the left one.
inline NiPoint3 operator-(const NiPoint3& a_left, const NiPoint3& a_right)
{
    return NiPoint3(a_left.x - a_right.x, a_left.y - a_right.y, a_left.z - a_right.z);
}

// The length of a vector.
inline float Length(const NiPoint3& a_vector)
{
    return std::sqrt(a_vector.x * a_vector.x + a_vector.y * a_vector.y + a_vector.z * a_vector.z);
}

extern CAM_ACTION g_cameraAction3252a58;     // data at 0x3252a58
extern Setting    g_hitRangeSetting20a5538;  // data at 0x20a5538
