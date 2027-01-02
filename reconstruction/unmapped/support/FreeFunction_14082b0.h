// Source exposure: mixed (type names in the pinned image and CrashLogger PDB names through the included headers; the pinned image listing).
// Code origin: written from the pinned image listing; the steps that encode and resize follow the merged unit at 0x14078b0 (unmapped/support/FreeFunction_14078b0)
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: EncodedText14082b0::Resize and EncodedText14082b0::Data, from ResizeText and TextData in reconstruction/unmapped/support/FreeFunction_14078b0.cpp
// WriteBytes14082b0, BytesNode14082b0, Slot00, kind, bytes, InlineBytes14082b0, block, count, local, Data, EncodedText14082b0, Resize, kInlineCapacity, a_length, oldSize, a_node: GUESS(low) STANDIN; the original owners are unknown
// EncodeBase64_13da400: from FreeFunction_13da400.h, labelled there
// Alloc_1268070: GUESS(low) STANDIN; from FreeFunction_1268070.h
// JsonWriter1300540, TextBuffer1407990, CheckedCopy1408590, Function13da690: from the included headers, labelled there
// bnet::impl::FixedString: EXE_RTTI; from the included FixedString_1349f30.h, labelled there; that the encoded text is an instance of it is a guess
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

#include "../buffers/CheckedCopy1408590.h"
#include "FixedString_1349f30.h"
#include "FreeFunction_1268070.h"
#include "FreeFunction_13da400.h"
#include "FreeFunction_13da690.h"
#include "JsonWriter1300540.h"

// Bytes held in place, or in a heap block when there are more. How many fit in place is not known.
struct InlineBytes14082b0
{
    // Returns the bytes, wherever they are kept.
    const std::uint8_t* Data() const { return block.empty() ? local : block.data(); }

    std::vector<std::uint8_t, Alloc_1268070<std::uint8_t>> block;     // 00
    std::size_t                                            count;     // 18
    std::uint8_t                                           local[1];  // 20
};

// A value of a document that holds plain bytes; a partial view.
class BytesNode14082b0
{
public:
    virtual void Slot00();  // 00

    std::int32_t       kind;   // 08
    InlineBytes14082b0 bytes;  // 10
};
static_assert(offsetof(BytesNode14082b0, kind) == 0x08, "BytesNode14082b0::kind offset");
static_assert(offsetof(BytesNode14082b0, bytes) == 0x10, "BytesNode14082b0::bytes offset");
static_assert(offsetof(InlineBytes14082b0, count) == 0x18, "InlineBytes14082b0::count offset");
static_assert(offsetof(InlineBytes14082b0, local) == 0x20, "InlineBytes14082b0::local offset");

// Text with room for 1499 characters in place. The merged InlineText1463e90 has the same layout, but no constructor and no destructor.
class EncodedText14082b0 : public bnet::impl::FixedString<1500, 1, 1, Alloc_1268070<char>>
{
public:
    static constexpr std::size_t kInlineCapacity = 1499;

    // Returns the characters for writing, wherever they are kept.
    char* Data() { return heap.capacity() > 0 ? heap.data() : local; }

    // Sets the length to a_length. Text in place is filled up with zeros, or moves to the heap when it no longer fits.
    void Resize(std::size_t a_length)
    {
        if (heap.capacity() > 0) {
            heap.resize(a_length + 1);
        } else if (a_length > kInlineCapacity) {
            heap.resize(a_length + 1);
            const std::size_t oldSize = length + 1;
            CheckedCopy1408590::Copy(heap.data(), heap.capacity(), local, oldSize);
        } else if (a_length > length) {
            std::memset(local + length, 0, a_length - length + 1);
        } else {
            local[a_length] = 0;
        }
        length = a_length;
    }
};
static_assert(sizeof(EncodedText14082b0) == 0x600, "EncodedText14082b0 size");

JsonWriter1300540 WriteBytes14082b0(const BytesNode14082b0& a_node);  // compared: 0x14082b0
