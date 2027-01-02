// Source exposure: mixed (community headers; CrashLogger PDB names; merged units; the pinned image listing; through bshavok/hkaSplineCompressedAnimation_c4ca40.h, the sources named there).
// Code origin: original reconstruction from the pinned image listing; the choice of frame and block follows the merged bshavok/hkaSplineCompressedAnimation_c4cfe0.cpp (MIT).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.00.23918-o2-noeh-root-includes.json
// 0xc4cd50 hkaSplineCompressedAnimation::SampleIndividualTransformTracks
// Adapted bodies: the choice of frame and block in SampleIndividualTransformTracks, from hkaSplineCompressedAnimation_c4cfe0::SampleIndividualFloatTracks in bshavok/hkaSplineCompressedAnimation_c4cfe0.cpp (MIT)
#include "hkaSplineCompressedAnimation_c4cd50.h"

// Samples only the transform tracks listed in a_tracks at a_time; a track number out of range gives an all-zero transform.
void hkaSplineCompressedAnimation::SampleIndividualTransformTracks(
    float a_time, const std::uint16_t* a_tracks, std::uint32_t a_numTracks, hkQsTransform* a_transformOut) const
{
    // Split the time into a frame and the fraction of the way to the next frame. The frame number is unsigned, so a_time
    // must not lie a whole frame or more before the start.
    const std::uint32_t numIntervals = GetNumOriginalFrames() - 1;
    const float         framePosition = (a_time / duration) * numIntervals;
    const std::uint32_t lastInterval = numIntervals - 1;
    std::uint32_t       frame = static_cast<std::uint32_t>(framePosition);
    float               fraction;
    if (frame > lastInterval) {
        // At or past the end: the end of the last interval.
        fraction = 1.0f;
        frame = lastInterval;
    } else {
        // Less than a frame before the start, frame is 0 and the difference is negative; that counts as the start.
        fraction = ClampToUnit(framePosition - frame);
    }

    // Neighbouring blocks share a frame, so each block covers one interval less than it has frames.
    const std::int32_t block = ClampIndex(frame / static_cast<std::uint32_t>(maxFramesPerBlock - 1), numBlocks);
    const std::uint32_t frameInBlock = frame - block * (maxFramesPerBlock - 1);

    // The curves need the time since the start of the block twice: in seconds, and as a whole frame of the block in one byte.
    const float         localTime = (frameInBlock + fraction) * frameDuration;
    const std::uint32_t wholeFrames = static_cast<std::uint32_t>(localTime * blockInverseDuration * (maxFramesPerBlock - 1));
    const std::uint8_t  quantizedTime = static_cast<std::uint8_t>(wholeFrames);

    for (std::uint32_t i = 0; i < a_numTracks; ++i) {
        // Havok numbers tracks and bones with signed 16-bit values (see hkaAnimationBinding); a negative one names no track.
        const std::int16_t track = static_cast<std::int16_t>(a_tracks[i]);
        if (track >= 0 && track < numberOfTransformTracks) {
            const std::uint8_t*  curves = GetTransformCurves(block, track);
            const TransformMask* mask = GetTransformMask(block, track);

            // One byte holds the number formats of all three curves.
            const std::uint8_t formats = mask->formats;
            const std::int32_t translationFormat = formats & 3;
            const std::int32_t rotationFormat = (formats >> 2) & 0xF;
            const std::int32_t scaleFormat = formats >> 6;

            // The curves of a track follow each other; each call moves the read position on to the next one.
            SampleTranslation(localTime, quantizedTime, mask->translation, translationFormat, curves, a_transformOut[i].translation);
            SampleRotation(localTime, quantizedTime, mask->rotation, rotationFormat, curves, &a_transformOut[i].rotation);
            SampleScale(localTime, quantizedTime, mask->scale, scaleFormat, curves, a_transformOut[i].scale);
        } else {
            SetZero(a_transformOut[i]);
        }
    }
}
