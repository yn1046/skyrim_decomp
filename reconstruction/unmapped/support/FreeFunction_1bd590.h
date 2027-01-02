// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// Function1bd590, FloorToInt, Vec3_1bd590, RefHandle_1bd590, Form_1bd590, Cell_1bd590, World_1bd590, CellAtCoordinates, Player_1bd590, GetWorldSpace, Hazard_1bd590, SpawnData_1bd590, g_player_3230778, g_origin_331c458, g_nullHandle_219e55c, SpawnHazard_7edab0, CreateRefHandle_17e640, x, y, z, handle, formType, refCount, hazard, cell, location, impactNormal, forwardVector, actorCause, duration, radius, magnitude, mustSpawn, persistent, ignoreRadiusCheck, unk00: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct Vec3_1bd590
{
    float x;
    float y;
    float z;
};

struct RefHandle_1bd590
{
    std::uint32_t handle;
};

struct Form_1bd590
{
    std::uint8_t unk00[0x1A];
    std::uint8_t formType;
};

struct Cell_1bd590;

struct World_1bd590
{
    Cell_1bd590* CellAtCoordinates(std::int32_t x, std::int32_t y);  // external: 0x1b4b50
};

struct Player_1bd590
{
    World_1bd590* GetWorldSpace();  // external: 0x2f3e00
};

struct Hazard_1bd590
{
    std::uint8_t unk00[0x28];
    std::uint32_t refCount;
};

struct SpawnData_1bd590
{
    Form_1bd590* hazard;             // 0x00
    Cell_1bd590* cell;               // 0x08
    Vec3_1bd590 location;            // 0x10
    Vec3_1bd590 impactNormal;        // 0x1C
    Vec3_1bd590 forwardVector;       // 0x28
    void* actorCause;                // 0x38
    float duration;                  // 0x40
    float radius;                    // 0x44
    float magnitude;                 // 0x48
    bool mustSpawn;                  // 0x4C
    bool persistent;                 // 0x4D
    bool ignoreRadiusCheck;          // 0x4E
};
static_assert(offsetof(SpawnData_1bd590, actorCause) == 0x38, "actorCause offset");
static_assert(offsetof(SpawnData_1bd590, ignoreRadiusCheck) == 0x4E, "ignoreRadiusCheck offset");

extern Player_1bd590* g_player_3230778;        // 0x3230778
extern const Vec3_1bd590 g_origin_331c458;     // 0x331c458
extern std::uint32_t g_nullHandle_219e55c;     // 0x219e55c

Hazard_1bd590* SpawnHazard_7edab0(const SpawnData_1bd590& data);  // external: 0x7edab0
void CreateRefHandle_17e640(RefHandle_1bd590* out, Hazard_1bd590* ref);  // external: 0x17e640

RefHandle_1bd590* Function1bd590(
    void* context,
    RefHandle_1bd590* out,
    Form_1bd590* baseForm,
    const Vec3_1bd590* pos,
    Cell_1bd590* cell,
    World_1bd590* worldSpace,
    bool persistent);  // compared: 0x1bd590
