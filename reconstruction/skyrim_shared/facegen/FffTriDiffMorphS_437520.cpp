// Source exposure: mixed (the pinned image listing; the 2013 linker map; CrashLogger PDB names; community declarations; the Fallout 4 sibling decompilation, for one name of an included header; a sibling symbol map).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x437520 FffTriDiffMorphS::ApplyMorphWeight
// CI hash: 0x437520 ?ApplyMorphWeight@FffTriDiffMorphS@@QEBAXPEAVNiAVObject@@M@Z
// GetBaseData, baseData, modelVertexCount, remaining, vertexAccess, vertex, deltaAccess, values, runsLeft, runAccess, runs, run, corner: GUESS(low)
// Adapted bodies: none
#include "FffTriDiffMorphS_437520.h"

namespace
{
    // The unmorphed vertices that an object carries, or null without an object. The function at 0x437b80, for the other
    // kind of morph, gets them in the same way.
    inline BSFaceGenBaseMorphExtraData* GetBaseData(const NiAVObject* a_object)
    {
        return a_object ? static_cast<BSFaceGenBaseMorphExtraData*>(a_object->GetExtraDataByName(g_baseMorphDataName31e76a8)) : nullptr;
    }
}

// Adds this morph, with a weight from -1 to 1, to the vertex copy that the object carries. The run lengths say which
// vertices have differences: a negative one skips groups of four vertices, another one is a number of groups that have
// them. The vertices after the last run all have differences.
// NOTE: original: the vertex copy is read without a null test, also when there is no object.
void FffTriDiffMorphS::ApplyMorphWeight(NiAVObject* a_object, float a_weight) const
{
    BSFaceGenBaseMorphExtraData* const baseData = GetBaseData(a_object);
    const std::uint32_t                modelVertexCount = baseData->modelVertexCount;
    if (a_weight >= -1.0f && a_weight <= 1.0f && modelVertexCount >= destVertexCount) {
        std::uint32_t           remaining = vertexCount;
        CompactingStoreAccessor vertexAccess;
        NiPoint3*               vertex = baseData->AccessBaseVerts(vertexAccess);
        a_weight *= scale;
        CompactingStoreAccessor deltaAccess;
        const std::int16_t*     values = GetDeltas(deltaAccess);
        std::uint32_t           runsLeft = runCount;
        CompactingStoreAccessor runAccess;
        // Without runs there is no list of them, as GetDeltas gives null without differences.
        const std::int8_t*      runs = runsLeft != 0 ? GetRuns(runAccess) : nullptr;
        while (runsLeft != 0) {
            --runsLeft;
            const std::int32_t run = *runs++;
            if (run < 0) {
                vertex += -run * 4;
            } else {
                remaining -= run * 4;
                for (std::int32_t n = run; n != 0; --n) {
                    for (std::uint32_t corner = 0; corner < 4; ++corner) {
                        vertex->x += *values++ * a_weight;
                        vertex->y += *values++ * a_weight;
                        vertex->z += *values++ * a_weight;
                        ++vertex;
                    }
                }
            }
        }
        for (std::uint32_t i = 0; i < remaining; ++i) {
            vertex->x += *values++ * a_weight;
            vertex->y += *values++ * a_weight;
            vertex->z += *values++ * a_weight;
            ++vertex;
        }
    }
}
