// Source exposure: mixed (names and declarations from the sibling decompilation; the pinned image listing).
// Code origin: adapted from the sibling decompilation; adapted bodies are named in the .cpp.
// SPDX-License-Identifier: CC0-1.0
// hkbBehaviorLinkingUtils_b2b5e0::SplitAnnotationToEventAndPayload, hkbBehaviorLinkingUtils_b2b5e0, SplitAnnotationToEventAndPayload: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); body and declarations adapted from the file named in the .cpp; where the sibling only has an address, the name is chosen here
// hkStringBuf_b2b5e0, Set, IndexOf, ChompStart, ChompEnd, ToLower, GetLength, Text, kNoEnd, kSeparator, data, size, capacityAndFlags, inlineText, a_text, a_char, a_start, a_end, a_count, a_annotation, a_eventName, a_payload, found, dot, start: GUESS(low); an annotation of the form event dot payload
#pragma once

#include <climits>

#include "hkContainerTempAllocator_caf80.h"

// A text buffer with room for a short text inside the object.
class hkStringBuf_b2b5e0 {
public:
    static constexpr int kNoEnd = INT_MAX;

    // An empty text in the storage of the object.
    hkStringBuf_b2b5e0() :
        data(inlineText),
        capacityAndFlags(static_cast<int>(sizeof(inlineText)) | static_cast<int>(0x80000000))
    {
        size = 1;
        inlineText[0] = 0;
    }
    explicit hkStringBuf_b2b5e0(const char* a_text);  // callee at 0xaad370
    // Gives back the storage of a long text.
    ~hkStringBuf_b2b5e0()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator& allocator = hkContainerTempAllocator::s_alloc;
            allocator.BufFree(data, capacityAndFlags & 0x3FFFFFFF);
        }
        data = nullptr;
        capacityAndFlags = static_cast<int>(0x80000000);
    }

    void Set(const char* a_text);                                          // callee at 0xaad6c0
    int IndexOf(char a_char, int a_start = 0, int a_end = kNoEnd) const;   // callee at 0xaad7a0
    void ChompStart(int a_count);                                          // callee at 0xaae1c0
    void ChompEnd(int a_count);                                            // callee at 0xaae210
    void ToLower();                                                        // callee at 0xaaeb10
    int GetLength() const { return size - 1; }
    const char* Text() const { return data; }

    char* data;            // 00
    int size;              // 08
    int capacityAndFlags;  // 0C
    char inlineText[0x80];  // 10
};

// Partial view of hkbBehaviorLinkingUtils: the annotation split. No data members: partial view of hkbBehaviorLinkingUtils.
class hkbBehaviorLinkingUtils_b2b5e0 {
public:
    static constexpr char kSeparator = '.';

    static unsigned int SplitAnnotationToEventAndPayload(const char* a_annotation, hkStringBuf_b2b5e0& a_eventName,
                                                         hkStringBuf_b2b5e0& a_payload);  // compared: 0xb2b5e0
};
