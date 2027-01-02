// Source exposure: mixed (the Fallout 4 sibling decompilation; community headers; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142290000_b_f4.cpp:291
// View_OnLineFormat, pParaText, ParaTextLen, pWidths, LineStartPos, NumCharsInLine, VisibleRectWidth, CurrentLineWidth, LineWidthBeforeWordWrap, DashSymbolWidth, Alignment, ProposedWordWrapPoint, UseHyphenation: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// DocViewLineFormat, TwipsToPixels, a_twips, a_view, a_line: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "GFxEditTextCharacter_d91ef0.h"

// A line that the document view is laying out, with its widths in twips.
struct DocViewLineFormat
{
    const wchar_t* pParaText;                // 00
    std::size_t    ParaTextLen;              // 08
    float*         pWidths;                  // 10
    std::size_t    LineStartPos;             // 18
    std::size_t    NumCharsInLine;           // 20
    float          VisibleRectWidth;         // 28
    float          CurrentLineWidth;         // 2C
    float          LineWidthBeforeWordWrap;  // 30
    float          DashSymbolWidth;          // 34
    std::uint8_t   Alignment;                // 38
    std::size_t    ProposedWordWrapPoint;    // 40
    bool           UseHyphenation;           // 48
};
static_assert(offsetof(DocViewLineFormat, UseHyphenation) == 0x48, "DocViewLineFormat::UseHyphenation offset");

// Converts a length from twips, twentieths of a pixel, to pixels.
inline float TwipsToPixels(float a_twips) { return a_twips / 20.0f; }
