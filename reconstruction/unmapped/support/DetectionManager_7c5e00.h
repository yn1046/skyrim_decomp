// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f60000_0_o2.cpp:175
// SPDX-License-Identifier: CC0-1.0
// DetectionManager, DetectionManager::DetectionManager, detectionQueue, detectionQueueLock, updatedDetectionStates, detectionStateCache: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// kDetectionStateCacheCapacity: GUESS(low)
// BSSpinLock, BSTArray, NiPointer: from the included headers, labelled there
#pragma once

#include <cstdint>

#include "../../bscore/BSSpinLock.h"
#include "../../bscore/BSTArray_73c7e0.h"
#include "../../gamebryo/nimain/NiPointer.h"

class ActorKnowledge;
class DetectionState;

// Keeps the actor knowledge that waits for a detection update, the detection states already updated and a cache of detection states.
class DetectionManager
{
public:
    static constexpr std::uint32_t kDetectionStateCacheCapacity = 128;

    DetectionManager();  // compared: 0x7c5e00

    BSTArray<NiPointer<ActorKnowledge>> detectionQueue;          // 00
    BSSpinLock                          detectionQueueLock;      // 18
    BSTArray<NiPointer<DetectionState>> updatedDetectionStates;  // 20
    BSTArray<NiPointer<DetectionState>> detectionStateCache;     // 38
};
static_assert(sizeof(DetectionManager) == 0x50, "DetectionManager size");
