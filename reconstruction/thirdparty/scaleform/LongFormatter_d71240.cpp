// Source exposure: mixed (pinned image listing, shared formatter declarations and public Fallout 4 sibling).
// Code origin: adapted from the cited sibling with sign and padding behavior from the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_6_o2.cpp:1360
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_a_o2.cpp:674
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_5_o2.cpp:799
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh-root-includes.json
// 0xd71240 Scaleform::LongFormatter::Convert
// Adapted bodies: LongFormatter::Convert from the cited f4blk_1421b0000_6_o2.cpp:1360 (CC0-1.0). Decimal signs, the zero case and field padding differ.
// CI hash: 0xd71240 ?Convert@LongFormatter@Scaleform@@UEAAXXZ
#include "LongFormatter_d71240.h"

// Convert an integer to the selected base and fit the result to the field width.
void Scaleform::LongFormatter::Convert()
{
    if (Converted()) {
        return;
    }
    // The caller must choose a width and precision that fit the fixed buffer.
    if (Precision || Value != 0) {
        if (IsLongLong) {
            ULongLong2String(Buff, _abs64(Value), true, Base);
        } else if (SignedValue) {
            ULong2String(Buff, std::labs(static_cast<long>(Value)), true, Base);
        } else {
            ULong2String(Buff, static_cast<unsigned long>(Value), true, Base);
        }
    }
    std::size_t length = GetLength();
    while (length < Precision) {
        *--ValueStr = '0';
        ++length;
    }
    if (!Precision || !Value) {
        PrefixChar = ' ';
    }
    if (Base == 10) {
        if (PrefixChar == '0') {
            length = GetLength();
            // When reserving a sign or blank, decimal zero padding requires a positive width.
            // Subtracting from zero would wrap the unsigned limit and write before Buff.
            while (length < Width - (ShowSign || BlankPrefix ? 1u : 0u)) {
                *--ValueStr = PrefixChar;
                ++length;
            }
        }
        AppendSignCharLeft(Value < 0);
    } else if ((Base == 8 || Base == 16) && Value && SharpSign) {
        if (Base == 16) {
            *--ValueStr = BigLetters ? 'X' : 'x';
        }
        *--ValueStr = '0';
    }
    if (BlankPrefix && !ShowSign) {
        PrefixChar = ' ';
        if (SignedValue && Value >= 0) {
            *--ValueStr = ' ';
        }
    }
    if (AlignLeft) {
        length = GetLength();
        if (length < Width) {
            char* dest = Buff + (sizeof(Buff) - 1 - Width);
            std::memmove(dest, ValueStr, length);
            ValueStr = dest;
            dest += length;
            while (length < Width) {
                *dest++ = Base != 10 ? PrefixChar : ' ';
                ++length;
            }
        }
    } else {
        length = GetLength();
        while (length < Width) {
            char* dest = ValueStr - 1;
            char fill = Base != 10 ? PrefixChar : ' ';
            ValueStr = dest;
            *dest = fill;
            ++length;
        }
    }
    SetConverted();
}
