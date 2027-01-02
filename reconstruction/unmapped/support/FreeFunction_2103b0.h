// Source exposure: binary-analysis (the pinned image listing).
// Code origin: the body and the cursor follow the merged unmapped/support/FreeFunction_20d450.h (a search in another tree of the same kind), checked against the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Adapted bodies: Function2103b0, from LookupLocalizedString_20d450; BTreeCursor_2103b0, from BTreeCursor_20d450 (both unmapped/support/FreeFunction_20d450.h)
// Function2103b0, TextPage_2103b0, CursorItem_2103b0, CursorTail_2103b0, BTreeCursor_2103b0, TextTree_2103b0, Find_20f6e0, Clear, g_textTree_21a3e90: GUESS(low) STANDIN
// entries00, count3FC, page00, ptr08, vals00, count10, items00, tail40, i, a_cursor, a_key, a_tableId, a_textId, a_offset: GUESS(low)
// LeafEntry210d70, Tree210c60, key, unk08, depth: from the included headers, labelled there; that the entries of this tree are those is a guess
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "LeafEntry210d70.h"

// A page of the tree that holds entries.
struct TextPage_2103b0
{
    LeafEntry210d70 entries00[85];  // 000, by text and table; the number after the key is the offset of the text
    std::uint32_t   count3FC;       // 3FC; the highest bit is not part of the number. guess: it marks a page with entries
};
static_assert(offsetof(TextPage_2103b0, count3FC) == 0x3FC, "TextPage_2103b0::count3FC offset");

// A page on the way down the tree.
struct CursorItem_2103b0
{
    CursorItem_2103b0();   // callee at 0x20e720
    ~CursorItem_2103b0();  // callee at 0x20ed30

    TextPage_2103b0* page00;  // 00
    void*            ptr08;   // 08
};
static_assert(sizeof(CursorItem_2103b0) == 0x10, "CursorItem_2103b0 size");

// The index in each page on the way, and how many pages there are.
struct CursorTail_2103b0
{
    std::uint32_t vals00[4];  // 00
    std::uint32_t count10;    // 10
};
static_assert(sizeof(CursorTail_2103b0) == 0x14, "CursorTail_2103b0 size");

// The way from the root of the tree to an entry. Declared again because the pages of the merged BTreeCursor_20d450 hold other
// entries and its items have another constructor and destructor.
struct BTreeCursor_2103b0
{
    // Starts with no pages.
    BTreeCursor_2103b0() { std::memset(&tail40, 0, sizeof(tail40)); }

    // Resets every used item and the number of pages.
    void Clear()
    {
        if (tail40.count10 != 0u) {
            std::uint32_t i = tail40.count10 - 1u;
            do {
                items00[i].ptr08 = nullptr;
                tail40.vals00[i] = 0u;
            } while (i-- != 0u);
            tail40.count10 = 0u;
        }
    }

    CursorItem_2103b0 items00[4];  // 00
    CursorTail_2103b0 tail40;      // 40
};
static_assert(offsetof(BTreeCursor_2103b0, tail40) == 0x40, "BTreeCursor_2103b0::tail40 offset");

// The tree of text entries, ordered by table and text.
struct TextTree_2103b0 : Tree210c60<LeafEntry210d70>
{
    // Finds the entry of a key, or the place where it belongs, and leaves the way there in the cursor.
    // noexcept: (a) the items of the cursor are alive at this call and need their destructors, (b) the exception table of 0x2103b0 has an
    // entry for a later call, the one at the end that destroys the items, and (c) 0x20f6e0 only searches and calls nothing, so it cannot throw.
    bool Find_20f6e0(BTreeCursor_2103b0* a_cursor, const std::uint64_t* a_key) noexcept;  // callee at 0x20f6e0
};
static_assert(offsetof(TextTree_2103b0, depth) == 0x1C, "TextTree_2103b0::depth offset");

// The merged FreeFunction_20dd20.h, which only deletes the tree, has it as g_objB_21a3e90 with a class without known members.
extern TextTree_2103b0* g_textTree_21a3e90;  // rva: 0x21a3e90

bool Function2103b0(std::uint32_t a_tableId, std::uint32_t a_textId, std::uint32_t& a_offset);  // compared: 0x2103b0
