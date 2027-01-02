// Source exposure: mixed (the pinned image listing and its run-time type information; CrashLogger PDB names and layouts; CommonLibSSE-NG declarations; through the included headers, the sources named there).
// Code origin: original reconstruction from the pinned image listing; ClampToUnit and ClampIndex follow the merged bshavok/hkaSplineCompressedAnimation_c4cfe0.cpp (MIT).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// hkaSplineCompressedAnimation: EXE_RTTI; the table in the image has this function in slot 04
// numFrames, numBlocks, maxFramesPerBlock, maskAndQuantizationSize, blockDuration, blockInverseDuration, frameDuration, blockOffsets, floatBlockOffsets, transformOffsets, floatOffsets, data, endian: CRASHLOGGER_PDB(59818@2026.10.24)
// Functionc4d780, Functionc4d800: GUESS(low); as the merged bshavok/hkaSplineCompressedAnimation_c4d780.h names these callees on its placeholder class
// SampleRotation, SampleFloat: GUESS(low); as the merged bshavok/hkaSplineCompressedAnimation_c4d720.h and _c4d880.h name them
// SampleIndividualTransformTracks: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); the table in the image has it in slot 06
// TransformMask, formats, translation, rotation, scale, GetBlockData, GetTransformMask, GetTransformCurves, SampleTranslation, SampleScale, ClampToUnit, ClampIndex, a_block, a_offset, a_track, a_value, a_index, a_count: GUESS(low)
// a_localTime, a_quantizedTime, a_mask, a_quantization, a_cursor, a_out, g_timerSamplePartialSpline1a16018: GUESS(low)
// hkaAnimation, hkQsTransform, Functionc52bd0, AddTimerCommand, g_timerEnd and the other names: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "bshavok/hkaAnimation_bfba70.h"
#include "bshavok/hkMonitorStream_bb3c80.h"
#include "unmapped/support/FreeFunction_c52bd0.h"

extern const char g_timerSamplePartialSpline1a16018[];  // data at 0x1a16018

// Returns the value from zero to one that is nearest to a_value.
inline float ClampToUnit(float a_value)
{
    float clamped = 0.0f;
    if (a_value >= 0.0f) {
        clamped = (a_value < 1.0f) ? a_value : 1.0f;
    }
    return clamped;
}

// Returns the valid index of a list of a_count items that is nearest to a_index.
inline std::int32_t ClampIndex(std::int32_t a_index, std::int32_t a_count)
{
    const std::int32_t raised = a_index > 0 ? a_index : 0;
    const std::int32_t last = a_count - 1;
    return raised < last ? raised : last;
}

// An animation that keeps its tracks as curves, in blocks of frames.
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    // Says how the three curves of one transform track are stored; a block starts with one of these for each track.
    struct TransformMask
    {
        std::uint8_t formats;      // 00; how the numbers are packed: two bits for the translation, four for the rotation, two for the scale
        std::uint8_t translation;  // 01
        std::uint8_t rotation;     // 02
        std::uint8_t scale;        // 03
    };

    void samplePartialTracks(float a_time, std::uint32_t a_maxNumTransformTracks, hkQsTransform* a_transformTracksOut,
        std::uint32_t a_maxNumFloatTracks, float* a_floatTracksOut, hkaChunkCache* a_cache) const override;  // 04, compared: 0xc4ca40

    void SampleIndividualTransformTracks(float a_time, const std::uint16_t* a_tracks, std::uint32_t a_numTracks, hkQsTransform* a_transformOut) const override;  // 06, compared: 0xc4cd50

    // Returns the packed data that stands a_offset bytes behind the start of a block.
    const void* GetBlockData(std::int32_t a_block, std::uint32_t a_offset) const
    {
        return Functionc52bd0(reinterpret_cast<char*>(data._data), blockOffsets._data, static_cast<std::uint32_t>(a_block), a_offset);
    }

    // Returns the mask of one transform track; the masks stand at the start of the block.
    const TransformMask* GetTransformMask(std::int32_t a_block, std::int32_t a_track) const
    {
        constexpr std::int32_t kMaskSize = sizeof(TransformMask);
        return static_cast<const TransformMask*>(GetBlockData(a_block, static_cast<std::uint32_t>(a_track * kMaskSize)));
    }

    // Returns the first of the three curves of one transform track.
    const std::uint8_t* GetTransformCurves(std::int32_t a_block, std::int32_t a_track) const
    {
        return static_cast<const std::uint8_t*>(GetBlockData(a_block, transformOffsets._data[a_block * numberOfTransformTracks + a_track]));
    }

    // The readers of one track of a block; each moves the cursor past what it read.
    void Functionc4d780(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, hkVector4& a_out) const;  // callee at 0xc4d780
    void SampleRotation(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, void* a_out) const;  // callee at 0xc4d720
    void Functionc4d800(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, hkVector4& a_out) const;  // callee at 0xc4d800
    void SampleFloat(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, float& a_out) const;  // callee at 0xc4d880

    // Reads the translation curve of a track; an axis without data is zero.
    void SampleTranslation(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, hkVector4& a_out) const
    {
        Functionc4d780(a_localTime, a_quantizedTime, a_mask, a_quantization, a_cursor, a_out);
    }

    // Reads the scale curve of a track; an axis without data is one.
    void SampleScale(float a_localTime, std::uint8_t a_quantizedTime, std::uint8_t a_mask, std::int32_t a_quantization, const std::uint8_t*& a_cursor, hkVector4& a_out) const
    {
        Functionc4d800(a_localTime, a_quantizedTime, a_mask, a_quantization, a_cursor, a_out);
    }

    std::int32_t           numFrames;                // 38
    std::int32_t           numBlocks;                // 3C
    std::int32_t           maxFramesPerBlock;        // 40
    std::int32_t           maskAndQuantizationSize;  // 44
    float                  blockDuration;            // 48
    float                  blockInverseDuration;     // 4C
    float                  frameDuration;            // 50
    hkArray<std::uint32_t> blockOffsets;             // 58
    hkArray<std::uint32_t> floatBlockOffsets;        // 68
    hkArray<std::uint32_t> transformOffsets;         // 78
    hkArray<std::uint32_t> floatOffsets;             // 88
    hkArray<std::uint8_t>  data;                     // 98
    std::int32_t           endian;                   // A8
};
static_assert(sizeof(hkaSplineCompressedAnimation) == 0xB0, "hkaSplineCompressedAnimation size");
