// Source exposure: mixed (the Fallout 4 sibling decompilation; merged units; the pinned image listing).
// Code origin: adapted from momusdigital/f4_decomp@ac7151ed (CC0-1.0), checked against the pinned image
// SPDX-License-Identifier: CC0-1.0
// 0xea2f30 GlyphCache::strengthenImage
// Adapted bodies: GlyphCache::strengthenImage
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_142430000_a_o2.cpp:180
#include "GlyphCache_e9f9a0_ea2f30.h"

// Raises or lowers the contrast of one glyph in an 8-bit image, inside the rectangle that the glyph fills.
// The distance of each pixel from the middle value `bias` is multiplied by `ratio`; a ratio of 1 changes nothing.
void GlyphCache::strengthenImage(GImage* image, std::uint32_t left, std::uint32_t top, std::uint32_t width,
    std::uint32_t height, float ratio, std::int32_t bias)
{
    constexpr std::int32_t kMaxValue = 255;

    if (ratio == 1.0f) {
        return;
    }

    for (std::uint32_t row = 0; row < height; ++row) {
        std::uint8_t* pixel = image->GetRow(top + row) + left;
        for (std::uint32_t column = 0; column < width; ++column, ++pixel) {
            // For a positive distance, the added half rounds to the nearest whole number.
            std::int32_t value = static_cast<std::int32_t>((*pixel - bias) * ratio + 0.5f) + bias;
            if (value < 0) {
                value = 0;
            }
            if (value > kMaxValue) {
                value = kMaxValue;
            }
            *pixel = static_cast<std::uint8_t>(value);
        }
    }
}
