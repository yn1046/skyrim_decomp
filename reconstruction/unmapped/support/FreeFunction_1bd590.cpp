// Source exposure: binary-analysis (the pinned image listing only).
// Code origin: original reconstruction from the pinned image listing
// SPDX-License-Identifier: CC0-1.0
// 0x1bd590 Function1bd590
// Adapted bodies: none
#include "FreeFunction_1bd590.h"

namespace
{
    // Floors a single-precision coordinate to a signed 32-bit integer.
    inline std::int32_t FloorToInt(float v)
    {
        float t = static_cast<float>(static_cast<std::int32_t>(v));
        if (v - t >= 0.0f)
        {
            return static_cast<std::int32_t>(t);
        }
        return static_cast<std::int32_t>(t - 1.0f);
    }
}

// Spawns a hazard form into the resolved cell and returns its reference handle.
RefHandle_1bd590* Function1bd590(
    void* context,
    RefHandle_1bd590* out,
    Form_1bd590* baseForm,
    const Vec3_1bd590* pos,
    Cell_1bd590* cell,
    World_1bd590* worldSpace,
    bool persistent)
{
    (void)context;
    Hazard_1bd590* spawned = nullptr;

    if (baseForm != nullptr && baseForm->formType == 0x33)
    {
        if (worldSpace != nullptr)
        {
            const std::int32_t cellX = FloorToInt(pos->x) >> 12;
            const std::int32_t cellY = FloorToInt(pos->y) >> 12;
            cell = worldSpace->CellAtCoordinates(cellX, cellY);
            if (cell == nullptr)
            {
                // NOTE: original calls GetWorldSpace here and discards the result when cell lookup fails.
                g_player_3230778->GetWorldSpace();
            }
        }

        if (cell != nullptr)
        {
            SpawnData_1bd590 data;
            data.impactNormal.x = g_origin_331c458.x;
            data.impactNormal.y = g_origin_331c458.y;
            data.impactNormal.z = g_origin_331c458.z;
            data.forwardVector.x = g_origin_331c458.x;
            data.forwardVector.y = g_origin_331c458.y;
            data.forwardVector.z = g_origin_331c458.z;
            data.actorCause = nullptr;
            data.duration = 0.0f;
            data.radius = 0.0f;
            data.magnitude = 0.0f;
            data.ignoreRadiusCheck = false;
            data.hazard = baseForm;
            data.cell = cell;
            data.location.x = pos->x;
            data.location.y = pos->y;
            data.location.z = pos->z;
            data.mustSpawn = true;
            data.persistent = persistent;
            spawned = SpawnHazard_7edab0(data);
        }
    }

    if (spawned != nullptr && (spawned->refCount & 0x3FF) == 0)
    {
        out->handle = g_nullHandle_219e55c;
        return out;
    }

    CreateRefHandle_17e640(out, spawned);
    return out;
}
