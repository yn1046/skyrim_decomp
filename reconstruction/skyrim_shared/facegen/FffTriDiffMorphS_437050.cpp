// Source exposure: mixed (the pinned image listing; the 2013 linker map; CrashLogger PDB names; community declarations; sibling decompilations, through the included headers).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x437050 FffTriDiffMorphS::ApplyMorphWeightToShape
// CI hash: 0x437050 ?ApplyMorphWeightToShape@FffTriDiffMorphS@@QEBAXPEAVBSGeometry@@M@Z
// shape, packed, destCount, remaining, runsLeft, runAccess, runs, heap, buffer, vertex, deltaAccess, values, run, corner: GUESS(low)
// Adapted bodies: none
#include "FffTriDiffMorphS_437050.h"

// Adds this morph, with a weight from -1 to 1, to the vertices of a dynamic mesh: unpacks them into a scratch block,
// changes them there and hands them back to the mesh. The run lengths are read as in ApplyMorphWeight.
// NOTE: original: a mesh with fewer vertices than the morph needs is left without the unlock.
void FffTriDiffMorphS::ApplyMorphWeightToShape(BSGeometry* a_geometry, float a_weight) const
{
    if (a_geometry && a_weight >= -1.0f && a_weight <= 1.0f) {
        BSDynamicTriShape* const shape = a_geometry->AsDynamicTriShape();
        const void* const        packed = shape->LockDynamicData();
        a_weight *= scale;
        const std::uint32_t destCount = destVertexCount;
        if (shape->vertexCount >= destCount) {
            std::uint32_t           remaining = vertexCount;
            std::uint32_t           runsLeft = runCount;
            CompactingStoreAccessor runAccess;
            // Without runs there is no list of them, as GetDeltas gives null without differences.
            const std::int8_t*      runs = runsLeft != 0 ? GetRuns(runAccess) : nullptr;
            ScrapHeap_ce10a0* const heap = GetThreadScrapHeap_cdd7e0(&ThreadScrapHeap::Instance(), 0);
            NiPoint3* const         buffer = static_cast<NiPoint3*>(heap->Allocate(destCount * sizeof(NiPoint3), kScrapAlignment));
            UnpackVertices_1018b60(packed, buffer, destCount);
            NiPoint3*               vertex = buffer;
            CompactingStoreAccessor deltaAccess;
            const std::int16_t*     values = GetDeltas(deltaAccess);
            // NOTE: original: whether the heap had a block is asked only here, after the vertices were unpacked.
            if (buffer) {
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
            shape->Functionefd7c0(buffer, false);
            shape->UnlockDynamicData();
            heap->Deallocate(buffer);
        }
    }
}
