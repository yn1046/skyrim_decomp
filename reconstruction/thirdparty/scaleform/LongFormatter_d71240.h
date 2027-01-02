// Source exposure: mixed (pinned image listing, shared formatter declarations and public Fallout 4 sibling).
// Code origin: adapted from the cited sibling with sign and padding behavior from the pinned image.
// SPDX-License-Identifier: CC0-1.0
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_6_o2.cpp:1360
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_a_o2.cpp:674
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_1421b0000_5_o2.cpp:799
// locale, Signs, LocaleProvider, GetSigns, Plus, Minus, AppendSign, UpperDigits, LowerDigits: GUESS(low) STANDIN
// LongFormatter, Convert, Base, SignedValue, IsLongLong, Value, Buff, GetLength, AppendSignCharLeft: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// NumericBase::ULongLong2String, separator, base: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0)
// Adapted bodies: GetLength from the LongFormatter declaration in f4blk_1421b0000_6_o2.cpp; ULongLong2String follows the unsigned 64-bit conversion in f4blk_1421b0000_a_o2.cpp:674.
// Value and base are used directly, with grouping by threes and separate tables for upper and lower case.
#pragma once
#include "thirdparty/scaleform/DoubleFormatter_d71090.h"
#include <cstdlib>
#include <cstring>

namespace Scaleform
{
struct Signs
{
    std::uint8_t unk00[0x20];
    unsigned Plus;   // 20
    unsigned Minus;  // 24
};
class LocaleProvider
{
public:
    virtual ~LocaleProvider();
    virtual void Slot01();
    virtual const Signs* GetSigns();
};
// The other MsgFormat views do not expose the locale provider at 0x20.
class MsgFormat
{
public:
    std::uint8_t unk00[0x20];
    LocaleProvider* locale;  // 20
};
extern const char UpperDigits[];
extern const char LowerDigits[];
char* AppendSign(char*, char*, unsigned);  // 0xd70b50

// The range check and grouping also occur in the 32-bit conversion at 0xd742c0.
// Write digits backwards, grouping decimal digits when a separator is available.
inline void NumericBase::ULongLong2String(char* buff, std::uint64_t value, bool separator, unsigned base)
{
    unsigned group = separator && base == 10 && SeparatorChar != 0 ? 3 : 1000;
    const char* digits;
    if (BigLetters) {
        digits = UpperDigits;
    } else {
        digits = LowerDigits;
    }
    if (base < 2 || base > 16) {
        return;
    }
    do {
        if (buff == ValueStr) {
            return;
        }
        unsigned rem = static_cast<unsigned>(value % base);
        value /= base;
        if (group == 0) {
            group = 3;
            *--ValueStr = SeparatorChar;
        }
        --group;
        *--ValueStr = digits[static_cast<unsigned char>(rem)];
    } while (value);
}

class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
{
public:
    void Convert() override;  // 03

    // Number of bytes already written, excluding the terminator.
    std::size_t GetLength() const { return sizeof(Buff) - 1 - (ValueStr - Buff); }

    // Use the locale's signs when the parent provides them.
    void AppendSignCharLeft(bool negative)
    {
        if (pParentFmt && pParentFmt->locale) {
            auto* signs = pParentFmt->locale->GetSigns();
            if (negative) {
                ValueStr = Scaleform::AppendSign(Buff, ValueStr, signs->Minus);
            } else if (ShowSign) {
                ValueStr = Scaleform::AppendSign(Buff, ValueStr, signs->Plus);
            }
        } else if (negative) {
            *--ValueStr = '-';
        } else if (ShowSign) {
            *--ValueStr = '+';
        }
    }

    unsigned Base : 5;      // 30
    bool SignedValue : 1;   // 34
    bool IsLongLong : 1;
    std::int64_t Value;     // 38
    char Buff[29];          // 40
};
static_assert(sizeof(LongFormatter) == 0x60, "LongFormatter size");
}
