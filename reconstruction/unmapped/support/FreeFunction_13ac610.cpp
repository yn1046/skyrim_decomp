// Source exposure: mixed (the pinned image listing; included project declarations, credited in their headers).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-gs.json
// 0x13ac610 DecodeTokenField_13ac610
// Adapted bodies: none.
#include "FreeFunction_13ac610.h"

#include <algorithm>
#include <cstring>

namespace
{
constexpr std::uint64_t kInvalidToken_13ac610 = 0x1000000000001;
constexpr int kObjectType_13ac610 = 1;
constexpr int kNullType_13ac610 = 7;

// Resets an inline text buffer to empty without freeing its heap block.
static inline void ClearText_13ac610(InlineText1270a00* a_text)
{
    a_text->length = 0;
    a_text->inlineText[0] = 0;
    a_text->heapEnd = a_text->heapBegin;
}
}  // namespace

// Decodes the middle dot-delimited segment of a_token as JSON and copies the target string field into a_out.
std::uint64_t DecodeTokenField_13ac610(const char* a_token, InlineText1270a00* a_out)
{
    std::size_t length;
    if (!a_token) {
        length = 0;
    } else {
        length = strnlen(a_token, static_cast<std::size_t>(-1));
    }

    const char* const end = a_token + length;
    const char* const firstDot = std::find(a_token, end, '.');
    if (firstDot == end) {
        return kInvalidToken_13ac610;
    }

    const char* const payloadBegin = firstDot + 1;
    if (payloadBegin == end) {
        return kInvalidToken_13ac610;
    }

    const char* const secondDot = std::find(payloadBegin, end, '.');
    if (secondDot == end) {
        return kInvalidToken_13ac610;
    }

    ByteBuffer_13ac610 decoded;
    const std::size_t payloadLength = static_cast<std::size_t>(secondDot - payloadBegin);
    decoded.Resize(ComputeDecodedSize_13da670(payloadBegin, payloadLength));

    std::uint32_t decodedLength = 0;
    DecodeBase64_13d9f30(payloadBegin, decoded.Data(), payloadLength, &decodedLength);
    if (decodedLength == 0) {
        return kInvalidToken_13ac610;
    }

    bnet::UniquePtr<ParsedDocument1426f20> document =
        ParseDocument14280f0(reinterpret_cast<const char*>(decoded.Data()), decoded.count);
    void* const root = GetDocumentRoot_142a470(&document);

    JsonObject_13ac610 member;
    if (FindObjectMember_142a370(root, Text_1b03810, &member) != 0) {
        return kInvalidToken_13ac610;
    }

    if (GetObjectType_142a4b0(&member) == kNullType_13ac610) {
        return 0;
    }

    if (GetObjectType_142a4b0(&member) != kObjectType_13ac610) {
        return kInvalidToken_13ac610;
    }

    JsonString_13ac610 field;
    if (!member.handle.Get() || ReadStringMember_1429aa0(&member, Text_1b03828, &field) != 0) {
        return kInvalidToken_13ac610;
    }

    ClearText_13ac610(a_out);
    a_out->Append(GetStringData_142b890(&field), GetStringLength_142c2c0(&field));
    return 0;
}
