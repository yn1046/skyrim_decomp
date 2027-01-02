// Source exposure: mixed (the pinned image listing and its run-time type information; through the included headers, CommonLibSSE-NG declarations and CrashLogger PDB names and layouts).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-reconstruction.json
// 0xbfe880 hkaQuantizedAnimation_bfe880::hkaQuantizedAnimation_bfe880
// Adapted bodies: none.
// a_binding, a_skeleton, a_tolerances, boneTolerances, boneBlock, slotTolerances, slotBlock, builder, i: GUESS(low)
#include "hkaQuantizedAnimation_bfe880.h"

// Looks the tolerances of every bone and every slot up, then packs the animation with them. The binding's clip is a partial view of hkaAnimation.
hkaQuantizedAnimation_bfe880::hkaQuantizedAnimation_bfe880(const QuantizedBuild::Binding& a_binding, const QuantizedBuild::Skeleton& a_skeleton,
    const TrackTolerances_bfe880& a_tolerances) :
    hkaAnimation(*reinterpret_cast<const hkaAnimation*>(a_binding.animation))
{
    const ToleranceArray_bfe880 boneTolerances(a_skeleton.bones.size);
    const ToleranceBlock_bfe880 boneBlock(boneTolerances);
    const ToleranceArray_bfe880 slotTolerances(a_skeleton.slots.size);
    const ToleranceBlock_bfe880 slotBlock(slotTolerances);

    for (int i = 0; i < boneBlock.count; ++i) {
        boneBlock.elements[i] = a_tolerances.palette[a_tolerances.transformIndices[i]];
    }
    for (int i = 0; i < slotBlock.count; ++i) {
        slotBlock.elements[i] = a_tolerances.palette[a_tolerances.slotIndices[i]];
    }

    Builder_bfe880 builder(*this);
    QuantizedBuild::BuildQuantizedAnimation(builder, a_binding, a_skeleton, boneTolerances, slotTolerances);
}
