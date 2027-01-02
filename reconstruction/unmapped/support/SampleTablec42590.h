// Source exposure: mixed (the pinned image listing; through the included headers, CommonLibSSE-NG declarations, sibling decompilation declarations and bodies and CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing.
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/staging/blk_00a80000_o2.cpp:3512 resembles ReadValue (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/staging/blk_00a80000_o2.cpp:3546 resembles ReadValue (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SampleTablec42590, Load, unk00, rows, Row, Column, Sample, key, columns, samples, first, second: GUESS(low)
// ReadValue, a_stream, a_value, componentSize: GUESS(low)
// BSTArray, NiBinaryStream: declared and labelled in the included headers
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/BSTArray_ce0980.h"
#include "bssystem/BSResourceNiBinaryStream_f01a70.h"

// Reads one four-byte value, and moves the position of the stream on by what was read.
template <class T>
inline void ReadValue(NiBinaryStream& a_stream, T& a_value)
{
    static_assert(sizeof(T) == 4, "only four-byte values");
    std::uint32_t componentSize = sizeof(T);
    a_stream._absoluteCurrentPos += a_stream._readFn(&a_stream, &a_value, sizeof(T), &componentSize, 1);
}

// guess: pairs of numbers, sorted into rows and columns that each have a number of their own.
class SampleTablec42590
{
public:
    struct Sample
    {
        float first;   // 00
        float second;  // 04
    };

    struct Column
    {
        float            key;      // 00
        BSTArray<Sample> samples;  // 08
    };

    struct Row
    {
        float            key;      // 00
        BSTArray<Column> columns;  // 08
    };

    // Reads all rows. The first value of the stream is skipped.
    void Load(NiBinaryStream& a_stream);  // compared: 0xc42590

    std::uint64_t unk00;  // 00
    BSTArray<Row> rows;   // 08
};
static_assert(sizeof(SampleTablec42590::Column) == 0x20, "Column size");
static_assert(sizeof(SampleTablec42590::Row) == 0x20, "Row size");

// Samples are plain numbers: nothing to set up and nothing to destroy.
template <>
inline void BSTArray<SampleTablec42590::Sample>::ConstructDefaultItems(std::uint32_t, std::uint32_t)
{
}
template <>
inline void BSTArray<SampleTablec42590::Sample>::DestructItems(std::uint32_t, std::uint32_t)
{
}

// noinline: the target calls this at 0xc42d70 out of line.
template <>
BSTArray<SampleTablec42590::Column>::~BSTArray();
