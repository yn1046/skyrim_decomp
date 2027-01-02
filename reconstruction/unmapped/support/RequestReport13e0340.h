// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through ServiceRequestBase_13d41d0.h).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// RequestReport13e0340, DescribeTexts, address, unk0000, unk1E28, unk1E30, a_textFields, a_listFields, a_message: GUESS(low) STANDIN; a partial view of the class of the merged RequestReport13e0f10, which declares the function with the number of names only
// FindText128eea0, a_text, a_wanted, Fill13d7230, a_offset, a_value, a_count, HideQuoted, a_from, quote, offset, valueEnd, kMaxQuoteDistance: GUESS(low)
// FieldName, FieldNameList, text, count, begin, FixedBuffer13d7180, Format, data, length, Function128ee70, kFormatAddress1b0cd58: from the included headers, labelled there
#pragma once

#include <cstddef>
#include <cstdint>

#include "FixedBuffer13d7180.h"
#include "FreeFunction_128ee70.h"
#include "RequestReport13e0f10.h"
#include "ServiceRequestBase_13d41d0.h"

// How many characters may stand between a name and the mark that opens its value.
constexpr std::ptrdiff_t kMaxQuoteDistance = 5;

const char* FindText128eea0(const char* a_text, const char* a_wanted);                                        // callee at 0x128eea0
void        Fill13d7230(FixedBuffer13d7180& a_text, std::size_t a_offset, char a_value, std::size_t a_count);  // callee at 0x13d7230

// Covers the quoted text that starts near a_from with stars; a text without a closing mark is covered to the end of the message, and
// then the result is false. a_text is the start of the message.
inline bool HideQuoted(FixedBuffer13d7180& a_message, const char* a_text, const char* a_from)
{
    const char* quote = Function128ee70(a_from, '"', false);
    if (quote && quote <= a_from + kMaxQuoteDistance) {
        ++quote;
        const std::size_t offset = quote - a_text;
        const char* valueEnd = Function128ee70(quote, '"', false);
        if (valueEnd) {
            Fill13d7230(a_message, offset, '*', valueEnd - quote);
        } else if (offset < a_message.length) {
            Fill13d7230(a_message, offset, '*', a_message.length - offset);
            return false;
        }
    }
    return true;
}

// guess: a finished request that is written to the log.
class RequestReport13e0340
{
public:
    // Describes the request in a_message and hides the values of the named fields.
    void DescribeTexts(const FieldNameList<10>& a_textFields, const FieldNameList<10>& a_listFields, const char* a_address,
                       FixedBuffer13d7180& a_message);  // compared: 0x13e0340

    std::uint8_t  unk0000[0x1E28];  // 0000
    std::uint64_t unk1E28;          // 1E28
    std::uint32_t unk1E30;          // 1E30
};
static_assert(offsetof(RequestReport13e0340, unk1E28) == 0x1E28, "RequestReport13e0340::unk1E28 offset");
static_assert(offsetof(RequestReport13e0340, unk1E30) == 0x1E30, "RequestReport13e0340::unk1E30 offset");
