// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142430000_a_o2.cpp:180
// row, pixel, column, value, kMaxValue: GUESS(low)
// GlyphCache: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); the alias
// GlyphCache_e9f9a0, GlyphCache_e9f9a0::strengthenImage, image, left, top, width, height, ratio, bias: from GlyphCache_e9f9a0.h, labelled there
// GImage, GImageBase, GetRow: from GImageInfo_e6c1a0.h, labelled there
#pragma once

#include "GImageInfo_e6c1a0.h"
#include "GlyphCache_e9f9a0.h"

// The cache of drawn glyph images, by the name that the Fallout 4 code gives it.
using GlyphCache = GlyphCache_e9f9a0;

