// Source exposure: mixed (the pinned image listing; community declarations; CrashLogger PDB names; merged units of this project).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// Actor and the classes around it: from Actor_67a7e0.h, labelled there
// TaskQueueInterface, Function6675a0, g_taskQueue3242650, kQueueDamageObject, IsNearZero, a_value: GUESS(low)
#pragma once

#include <cmath>

#include "../../unmapped/support/FreeFunction_421cc0.h"
#include "../../unmapped/support/FreeFunction_6e49e0.h"
#include "Actor_67a7e0.h"

class TaskQueueInterface
{
public:
    void Function6675a0(std::uint32_t a_kind, TESObjectREFR* a_ref, ...);  // callee at 0x6675a0, queues a task with its arguments
};

// The queued counterpart of TESObjectREFR::DamageObject.
constexpr std::uint32_t kQueueDamageObject = 0x116C;

extern TaskQueueInterface* g_taskQueue3242650;  // data at 0x3242650

// Whether a number is zero but for rounding.
inline bool IsNearZero(float a_value) { return !(std::fabs(a_value) > 0.0001f); }
