// Source exposure: mixed (pinned image listing, CrashLogger layouts and the project headers with community and sibling declarations).
// Code origin: original reconstruction with the world lock adapted from bhkWorld_104ac30.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// bhkWorld, ahkpWorld, bhkWorld::PickObject: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); as in bhkWorld.h and bhkWorld_104ac30.h
// Guard104be80, Cast, CopyHit, g_pickTimer, g_limit, g_altLimit, g_pickEnabled, g_useAlt, g_zeroRay, g_epsilon: GUESS(low)
// WorldLockMode, kRead, kWrite, kReleased, mode, world, g_worldLockEnabled, g_stepTime3336520, Sort, kXYZ, kMagnitude: GUESS(low)
// ahkpWorld::userData, hkpShapeRayCastOutput: CRASHLOGGER_PDB(59818@2026.10.24); same owner field as bhkWorld_104ac30.h, also confirmed in powerof3/CommonLibSSE@654e55f include/RE/A/ahkpWorld.h:18
// hkpWorldRayCastOutput::Reset, bhkWorld::Unk_32: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the latter takes flags as in bhkWorld_104ac30.h
// Adapted bodies: Guard104be80 follows WorldLock from bshavok/bhkWorld_104ac30.h (MIT), with the world accessors from bhkSerializable_1082510.h.
// bhkPickData, hkpWorldRayCastInput, hkpWorldRayCastOutput, hkpAllRayHitCollector, hkpAllRayHitTempCollector, hkpClosestRayHitCollector, hkpRayHitCollector: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// normal, hitFraction, extraInfo, shapeKey, shapeKeys, shapeKeyIndex, rootCollidable, rayInput, rayOutput, ray, aabbCache, pickFailed, earlyOutHitFraction, hits, rayHit: CRASHLOGGER_PDB(59818@2026.10.24)
// closestRayHitCollector, allRayHitCollector, allRayHitTempCollector, enableShapeCollectionFilter, worldLock: CRASHLOGGER_PDB(59818@2026.10.24)
// from, to, filterInfo, hkpCollidable: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GetWorld1, GetWorld2, bhkSerializable_1082510 and BSReadWriteLock: from bhkSerializable_1082510.h and bscore/BSReadWriteLock.h
// hkpWorld, hkpWorldRayCaster, hkVector4, hkTimerCommandAdd: from hkpWorld_b598c0.h
#pragma once
#include "bshavok/hkpWorld_b598c0.h"
#include "bshavok/hkArray.h"
#include "bshavok/bhkSerializable_1082510.h"
#include "bscore/BSReadWriteLock.h"

// The generated bhkPickData header includes a different hkVector4.
// Keep the collector layouts here through the fields used for picking.
class hkpCollidable;
struct hkpWorldRayCastInput
{
    hkVector4 from;
    hkVector4 to;
    bool enableShapeCollectionFilter;
    std::uint32_t filterInfo;
};

struct hkpShapeRayCastOutput
{
    __m128 normal;  // hkVector4 stored and copied as four floats.
    float hitFraction;
    int extraInfo;
    unsigned shapeKey;
    int unk1C;  // Copied along with the hit, also present in hkpShapeRayCastCollectorOutput.
    unsigned shapeKeys[8];
    int shapeKeyIndex;
};
static_assert(sizeof(hkpShapeRayCastOutput) == 0x50, "shape hit size");

struct hkpWorldRayCastOutput : hkpShapeRayCastOutput
{
    const hkpCollidable* rootCollidable;
    // Reset the hit and the first shape key.
    void Reset()
    {
        rootCollidable = nullptr;
        hitFraction = 1.0f;
        extraInfo = -1;
        shapeKey = -1;
        shapeKeyIndex = 0;
        shapeKeys[0] = -1;
    }
    // Copy the hit fields and all the keys.
    void CopyHit(const hkpWorldRayCastOutput& a_other)
    {
        normal = a_other.normal;
        hitFraction = a_other.hitFraction;
        extraInfo = a_other.extraInfo;
        shapeKey = a_other.shapeKey;
        unk1C = a_other.unk1C;
        for (int i = 0; i < 8; ++i) {
            shapeKeys[i] = a_other.shapeKeys[i];
        }
        shapeKeyIndex = a_other.shapeKeyIndex;
        rootCollidable = a_other.rootCollidable;
    }
};
// hkpCdBody, hkpShapeRayCastCollectorOutput, AddRayHit: CRASHLOGGER_PDB(59818@2026.10.24); argument types as in hkHeightFieldRayForwardingCollector_10d3820.h
struct hkpCdBody;
struct hkpShapeRayCastCollectorOutput;
class hkpRayHitCollector
{
public:
    virtual void AddRayHit(const hkpCdBody&, const hkpShapeRayCastCollectorOutput&) = 0;
    virtual ~hkpRayHitCollector();
    float earlyOutHitFraction;
};
static_assert(sizeof(hkpWorldRayCastOutput) == 0x60, "world hit size");
struct hkpClosestRayHitCollector : hkpRayHitCollector
{
    void AddRayHit(const hkpCdBody&, const hkpShapeRayCastCollectorOutput&) override;
    hkpWorldRayCastOutput rayHit;
};
struct hkpAllRayHitCollector : hkpRayHitCollector
{
    void AddRayHit(const hkpCdBody&, const hkpShapeRayCastCollectorOutput&) override;
    void Sort();  // 0x10a0670
    hkArray<hkpWorldRayCastOutput> hits;
};
struct hkpAllRayHitTempCollector : hkpRayHitCollector
{
    void AddRayHit(const hkpCdBody&, const hkpShapeRayCastCollectorOutput&) override;
    void Sort();  // 0x107f400
    hkArray<hkpWorldRayCastOutput> hits;
};
struct bhkPickData
{
    hkpWorldRayCastInput rayInput;
    hkpWorldRayCastOutput rayOutput;
    hkVector4 ray;
    unsigned char* aabbCache;
    hkpClosestRayHitCollector* closestRayHitCollector;
    hkpAllRayHitCollector* allRayHitCollector;
    hkpAllRayHitTempCollector* allRayHitTempCollector;
    bool pickFailed;
};
static_assert(offsetof(bhkPickData, pickFailed) == 0xC0, "pick flag");
extern bool g_worldLockEnabled;
extern float g_stepTime3336520;
extern bool g_pickEnabled;
extern bool g_useAlt;
extern float g_limit;
extern float g_altLimit;
extern const char g_pickTimer[];
extern const __m128 g_zeroRay;
extern const __m128 g_epsilon;

class bhkWorld;
class ahkpWorld : public hkpWorld
{
public:
    std::uint64_t unkD8[107];
    bhkWorld* userData;
};
static_assert(offsetof(ahkpWorld, userData) == 0x430, "owner");

// bhkWorld.h only exposes the world state at 0x48. The ray cast needs the
// broad phase and collision filter from the other hkpWorld view instead.
class bhkWorld : public bhkSerializable_1082510
{
public:
    virtual bool Unk_32(std::uint32_t a_flags);  // 32, as in bhkWorld_104ac30.h
    virtual bool PickObject(bhkPickData& data);  // 33
    std::uint8_t unk20[0xC578];
    BSReadWriteLock worldLock;  // C598
};
static_assert(offsetof(bhkWorld, worldLock) == 0xC598, "lock position");
enum class WorldLockMode : unsigned { kRead, kWrite };
struct Guard104be80
{
    // Acquire the owner's lock when world locking is active.
    Guard104be80(const bhkWorld& a_world, WorldLockMode a_mode) : mode(a_mode)
    {
        world = a_world.GetWorld2();
        if (world && world->userData && g_worldLockEnabled) {
            if (mode == WorldLockMode::kRead) {
                world->userData->worldLock.LockForRead();
            } else {
                world->userData->worldLock.LockForWrite();
            }
        }
    }
    // Release the selected side of the lock.
    ~Guard104be80()
    {
        if (world && world->userData && g_worldLockEnabled) {
            if (mode == WorldLockMode::kRead) {
                world->userData->worldLock.UnlockForRead();
            } else {
                world->userData->worldLock.UnlockForWrite();
            }
        }
    }
    ahkpWorld* world;
    WorldLockMode mode;
};
