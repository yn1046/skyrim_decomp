// Source exposure: mixed (the pinned image listing; included project declarations, credited in their headers).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// DecodeTokenField_13ac610, ByteBuffer_13ac610, JsonObject_13ac610, JsonString_13ac610, kInvalidToken_13ac610, kObjectType_13ac610, kNullType_13ac610, ComputeDecodedSize_13da670, DecodeBase64_13d9f30, GetDocumentRoot_142a470, FindObjectMember_142a370, GetObjectType_142a4b0, ReadStringMember_1429aa0, GetStringLength_142c2c0, GetStringData_142b890, Text_1b03810, Text_1b03828, Data, ClearText_13ac610, handle, a_token, a_out, a_input, a_inputLength, a_output, a_outLength, a_doc, a_root, a_key, a_object, a_value, a_text, length, end, firstDot, payloadBegin, secondDot, payloadLength, decoded, decodedLength, document, root, member, field: GUESS(low) STANDIN
// InlineVector127af60, InlineText1270a00, ParsedDocument1426f20, ParseDocument14280f0, bnet::UniquePtr: declared and labelled in the included headers
// Adapted bodies: none.
#pragma once

#include <cstddef>
#include <cstdint>

#include "../buffers/InlineText1270a00.h"
#include "../buffers/InlineVector127af60.h"
#include "FreeFunction_14280f0.h"
#include "UniquePtr.h"

// noinline: the target calls this instantiation out of line at 0x13ac8e0.
extern template void InlineVector127af60<std::uint8_t, 0x3E8>::Resize(std::size_t a_size);

// Inline byte buffer that clears its heap vector and count on destruction.
struct ByteBuffer_13ac610 : InlineVector127af60<std::uint8_t, 0x3E8>
{
    // Starts empty with zero count.
    ByteBuffer_13ac610()
    {
        count = 0;
    }

    // Clears the heap vector and resets the element count before freeing storage.
    ~ByteBuffer_13ac610()
    {
        if (!heap.empty()) {
            heap.clear();
        }
        count = 0;
    }

    // Returns a pointer to the active byte storage.
    std::uint8_t* Data()
    {
        return heap.empty() ? items : heap.data();
    }
};

// Opaque handle for a parsed JSON node owned via bnet::UniquePtr.
struct JsonObject_13ac610
{
    JsonObject_13ac610();  // callee at 0x1428020

    // Releases the owned node handle on destruction.
    ~JsonObject_13ac610() = default;

    bnet::UniquePtr<void> handle;  // 00
};

// Opaque handle for a parsed JSON string value owned via bnet::UniquePtr.
struct JsonString_13ac610
{
    JsonString_13ac610();  // callee at 0x1428260

    // Releases the owned string handle on destruction.
    ~JsonString_13ac610() = default;

    bnet::UniquePtr<void> handle;  // 00
};

extern const char Text_1b03810[];  // data: 0x1b03810
extern const char Text_1b03828[];  // data: 0x1b03828

std::size_t ComputeDecodedSize_13da670(const char* a_input, std::size_t a_inputLength);  // callee at 0x13da670
void DecodeBase64_13d9f30(const char* a_input, std::uint8_t* a_output, std::size_t a_inputLength, std::uint32_t* a_outLength);  // callee at 0x13d9f30
void* GetDocumentRoot_142a470(bnet::UniquePtr<ParsedDocument1426f20>* a_doc);  // callee at 0x142a470
int FindObjectMember_142a370(void* a_root, const char* a_key, JsonObject_13ac610* a_out);  // callee at 0x142a370
int GetObjectType_142a4b0(const JsonObject_13ac610* a_object);  // callee at 0x142a4b0
int ReadStringMember_1429aa0(const JsonObject_13ac610* a_object, const char* a_key, JsonString_13ac610* a_out);  // callee at 0x1429aa0
std::size_t GetStringLength_142c2c0(const JsonString_13ac610* a_value);  // callee at 0x142c2c0
const char* GetStringData_142b890(const JsonString_13ac610* a_value);  // callee at 0x142b890

// Decodes the middle dot-delimited segment of a_token as JSON and copies the target string field into a_out.
std::uint64_t DecodeTokenField_13ac610(const char* a_token, InlineText1270a00* a_out);  // compared: 0x13ac610
