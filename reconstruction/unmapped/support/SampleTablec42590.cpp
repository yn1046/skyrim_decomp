// Source exposure: mixed (the pinned image listing; through the included headers, CommonLibSSE-NG declarations, sibling decompilation declarations and bodies and CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing.
// Sibling source: momusdigital/fnv_decomp@2b07cb3e src/staging/blk_00a80000_o2.cpp:3512 resembles ReadValue (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/staging/blk_00a80000_o2.cpp:3546 resembles ReadValue (found by the origin check after drafting; not opened while drafting; nothing was adapted from it; CC0-1.0)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xc42590 SampleTablec42590::Load
// CI hash: 0xc42590 ?Load@SampleTablec42590@@QEAAXAEAVNiBinaryStream@@@Z
// Adapted bodies: none
#include "SampleTablec42590.h"

// Reads all rows. The first value of the stream is skipped.
void SampleTablec42590::Load(NiBinaryStream& a_stream)
{
    std::uint32_t skipped;
    ReadValue(a_stream, skipped);

    std::uint32_t numRows = 0;
    std::uint32_t numColumns = 0;
    std::uint32_t numSamples = 0;
    ReadValue(a_stream, numRows);
    rows.Resize(numRows);
    for (std::uint32_t i = 0; i < numRows; ++i) {
        ReadValue(a_stream, rows[i].key);
        ReadValue(a_stream, numColumns);
        rows[i].columns.Resize(numColumns);
        for (std::uint32_t j = 0; j < numColumns; ++j) {
            ReadValue(a_stream, rows[i].columns[j].key);
            ReadValue(a_stream, numSamples);
            rows[i].columns[j].samples.Resize(numSamples);
            for (std::uint32_t k = 0; k < numSamples; ++k) {
                ReadValue(a_stream, rows[i].columns[j].samples[k].first);
                ReadValue(a_stream, rows[i].columns[j].samples[k].second);
            }
        }
    }
}
