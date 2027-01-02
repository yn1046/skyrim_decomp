// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image.
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140f60000_0_o2.cpp:175
// SPDX-License-Identifier: CC0-1.0
// 0x7c5e00 DetectionManager::DetectionManager
// Adapted bodies: DetectionManager::DetectionManager
#include "DetectionManager_7c5e00.h"

// Starts with nothing queued for a detection update and reserves room in the detection state cache.
DetectionManager::DetectionManager() :
    detectionQueue(0),
    detectionStateCache(kDetectionStateCacheCapacity)
{
}
